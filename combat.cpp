#include "combat.h"
#include "abilities.h"
#include "config.h"
#include "rng.h"
#include "ui.h"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using std::cout;

namespace
{
    // ---------------- Damage ----------------

    // ONE damage formula, written once. usesMagic decides mAtk-vs-mDef
    // or atk-vs-defense, and both sides' abilities bend the numbers.
    // powerPercent scales the hit: 100 = a normal swing, 50 = the
    // half-damage extra arrow, 60 = each blow of a Double Hit.
    int computeDamage(Combatant& attacker, const Combatant& target,
                      bool& wasCrit, bool afterDefend, int powerPercent)
    {
        Ability atkAbility = effectiveAbility(attacker);
        Ability defAbility = effectiveAbility(target);

        // Base damage: attack stat minus the matching defense stat.
        // Piercing only lets half of the target's defense count.
        int defenseUsed = attacker.usesMagic ? target.mDef : target.defense;
        if (atkAbility == Ability::Piercing)
            defenseUsed /= 2;

        int attackUsed = attacker.usesMagic ? attacker.mAtk : attacker.atk;

        // The damage floor scales with attack (at least atk / 8): even
        // into a wall of armor you chip real damage. This kills the old
        // "unlucky roll = 1 damage forever" round-1 runs.
        int minDamage = std::max(Config::MIN_DAMAGE, attackUsed / Config::MIN_DAMAGE_DIV);

        int damage = std::max(attackUsed - defenseUsed, minDamage);

        // Percent bonuses stack additively: 100 means "no change",
        // Reckless pushes it to 130, and so on.
        int percent = 100;
        if (atkAbility == Ability::Reckless)
            percent += Config::RECKLESS_DEALT;
        if (atkAbility == Ability::HeavyDraw)
            percent += Config::HEAVY_DRAW_BONUS;
        if (atkAbility == Ability::SetStance && afterDefend)
            percent += Config::SET_STANCE_BONUS;
        if (atkAbility == Ability::FirstBlood
            && target.hp * 100 > target.maxHp * Config::FIRST_BLOOD_HP)
            percent += Config::FIRST_BLOOD_BONUS;
        if (defAbility == Ability::Reckless)         // Reckless cuts both ways
            percent += Config::RECKLESS_TAKEN;
        percent += attacker.bonusDamagePct;          // boss+bodyguard synergy (0 for everyone else)
        damage = damage * percent / 100;

        // Crit roll. Precision adds a flat bonus; Overwhelm adds +5%
        // for every turn that went by without a crit. Aiming (from the
        // Aim action) skips the roll entirely - guaranteed crit.
        int critChance = Config::CRIT_CHANCE;
        if (atkAbility == Ability::Precision)
            critChance += Config::PRECISION_CRIT_BONUS;
        if (atkAbility == Ability::Overwhelm)
            critChance += attacker.critStacks * Config::OVERWHELM_STACK;

        wasCrit = attacker.aiming || percentChance(critChance);
        attacker.aiming = false;   // an aimed shot is spent once fired

        if (wasCrit)
        {
            double mult = (atkAbility == Ability::Overwhelm)
                ? Config::OVERWHELM_CRIT_MULT
                : Config::CRIT_MULT;
            damage = static_cast<int>(damage * mult);
            attacker.critStacks = 0;               // Overwhelm resets on a crit
        }
        else if (atkAbility == Ability::Overwhelm)
        {
            attacker.critStacks += 1;              // ...and grows on a miss
        }

        // Defend halves incoming damage - unless a Piercing lance
        // goes straight through the guard.
        if (target.defending && atkAbility != Ability::Piercing)
            damage /= 2;

        // Weaker extra hits (second arrows, double hits) scale down here.
        damage = damage * powerPercent / 100;

        return std::max(damage, minDamage);
    }

    // One landed hit: deal the damage, then apply the attacker's
    // on-hit effect (burn, lifesteal, armor crush...). doAttack()
    // calls this once for a normal attack, more for multi-hits.
    // Returns the damage dealt, so Riposte can counter based on what
    // actually got through.
    int strike(Combatant& attacker, Combatant& target,
               int powerPercent, bool afterDefend)
    {
        bool wasCrit = false;
        int damage = computeDamage(attacker, target, wasCrit, afterDefend, powerPercent);

        if (wasCrit)
            cout << "\nCritical hit!\n";

        target.hp = std::max(target.hp - damage, 0);

        cout << "\n" << attacker.name << " dealt " << damage << " damage!\n"
             << target.name << " Hp: " << target.hp << " / " << target.maxHp << "\n";

        // ---- On-hit effects: things that happen because the hit landed ----
        switch (effectiveAbility(attacker))
        {
        case Ability::ArmorCrusher:
            // Permanently shave the target's defense - stacks every hit.
            target.defense = std::max(target.defense - Config::ARMOR_CRUSH_AMOUNT, 0);
            cout << target.name << "'s armor is crushed! Def is now "
                 << target.defense << ".\n";
            break;

        case Ability::Ignite:
            // (Re)apply the Burn status - refreshes the duration.
            target.burnTurns = Config::BURN_DURATION;
            cout << target.name << " is burning!\n";
            break;

        case Ability::Siphon:
            // Sip a little Mp back with every hit (never above max).
            attacker.mp = std::min(attacker.mp + Config::SIPHON_MP, attacker.maxMp);
            cout << attacker.name << " siphons " << Config::SIPHON_MP << " Mp.\n";
            break;

        case Ability::Lifesteal:
        {
            // Heal for a cut of the damage just dealt.
            int healed = std::max(damage * Config::LIFESTEAL_PERCENT / 100, 1);
            attacker.hp = std::min(attacker.hp + healed, attacker.maxHp);
            cout << attacker.name << " drains " << healed << " Hp! ("
                 << attacker.hp << " / " << attacker.maxHp << ")\n";
            break;
        }

        case Ability::ManaBurn:
            // Attack your resources, not just your health.
            target.mp = std::max(target.mp - Config::MANA_BURN_AMOUNT, 0);
            cout << target.name << " loses " << Config::MANA_BURN_AMOUNT
                 << " Mp! (" << target.mp << " / " << target.maxMp << ")\n";
            break;

        case Ability::StunStrike:
            // Stun empties the turn gauge - the victim charges up again.
            if (percentChance(Config::STUN_CHANCE))
            {
                target.gauge = 0;
                cout << target.name << " is stunned and loses all momentum!\n";
            }
            break;

        default:
            break;   // most abilities have no on-hit extra
        }

        // Let each hit land on the screen before the next thing
        // happens - the pause is what keeps pack fights readable.
        beat();

        return damage;
    }

    // A full attack action. Handles dodges, multi-hits, the elemental
    // roll, and the defender's Riposte counter - then hands each
    // individual hit to strike().
    // aoePool: the whole enemy pack, passed only for PLAYER attacks -
    // it lets the Tome's Wind gust sweep every enemy on the field.
    void doAttack(Combatant& attacker, Combatant& target, bool afterDefend,
                  std::vector<Combatant>* aoePool = nullptr)
    {
        Ability atkAbility = effectiveAbility(attacker);
        Ability defAbility = effectiveAbility(target);

        // Evasive: chance the entire attack whiffs.
        if (defAbility == Ability::Evasive && percentChance(Config::EVASIVE_CHANCE))
        {
            cout << "\n" << target.name << " dodges the attack completely!\n\n";
            waitForKey();
            return;
        }

        // Total damage the TARGET received this attack - Riposte
        // counters based on this, not on anyone's attack stat.
        // (Hits on OTHER enemies, like the Wind gust, don't count.)
        int damageReceived = 0;

        if (atkAbility == Ability::ElementalRoll)
        {
            // The Tome picks a random element for every attack.
            switch (randRange(1, 3))
            {
            case 1:   // Fire: the hit leaves a Burn behind
                cout << "\n" << attacker.name << " casts Fire!\n";
                damageReceived += strike(attacker, target, 100, afterDefend);
                if (target.isAlive())
                {
                    target.burnTurns = Config::BURN_DURATION;
                    cout << target.name << " is burning!\n";
                }
                break;

            case 2:   // Wind: a full hit, plus a gust that sweeps the field
            {
                cout << "\n" << attacker.name << " casts Wind!\n";
                damageReceived += strike(attacker, target, 100, afterDefend);

                // The gust hits every OTHER living enemy at half power
                // - the one area attack in the game (so far).
                bool sweptSomeoneElse = false;
                if (aoePool)
                {
                    for (Combatant& other : *aoePool)
                    {
                        if (&other != &target && other.isAlive())
                        {
                            strike(attacker, other, 50, afterDefend);
                            sweptSomeoneElse = true;
                        }
                    }
                }

                // Alone on the field? The gust doubles back instead -
                // the old solo double-hit is preserved.
                if (!sweptSomeoneElse && target.isAlive())
                    damageReceived += strike(attacker, target, 50, afterDefend);
                break;
            }

            default:  // Thunder: a normal hit that may Stun
                cout << "\n" << attacker.name << " casts Thunder!\n";
                damageReceived += strike(attacker, target, 100, afterDefend);
                if (target.isAlive() && percentChance(Config::STUN_CHANCE))
                {
                    target.gauge = 0;   // same stun as Stun Strike: gauge wiped
                    cout << target.name << " is stunned and loses all momentum!\n";
                }
                break;
            }
        }
        else if (atkAbility == Ability::DoubleHit)
        {
            // Two lighter blows instead of one full one.
            damageReceived += strike(attacker, target, Config::DOUBLE_HIT_POWER, afterDefend);
            if (target.isAlive())
                damageReceived += strike(attacker, target, Config::DOUBLE_HIT_POWER, afterDefend);
        }
        else if (atkAbility == Ability::Reckless)
        {
            // Reckless Cleave: hit the primary full-force, then carry
            // the swing into every OTHER enemy at reduced power. The
            // +15% damage-taken penalty (in computeDamage) is the
            // price of swinging so wide. (aoePool is null for enemy
            // attacks, but enemies never have Reckless anyway.)
            cout << "\n" << attacker.name << " cleaves through the enemies!\n";
            damageReceived += strike(attacker, target, 100, afterDefend);
            if (aoePool)
                for (Combatant& other : *aoePool)
                    if (&other != &target && other.isAlive())
                        strike(attacker, other, Config::CLEAVE_POWER, afterDefend);
        }
        else if (atkAbility == Ability::Piercing)
        {
            // Piercing thrust: skewer the primary, then drive on
            // through to ONE enemy behind at reduced power. (Its Def
            // and Defend piercing live in computeDamage and still
            // apply. aoePool is null for enemy Lancers, so theirs
            // just hits the single player - correct.)
            damageReceived += strike(attacker, target, 100, afterDefend);
            if (aoePool)
                for (Combatant& other : *aoePool)
                    if (&other != &target && other.isAlive())
                    {
                        cout << "\nThe thrust drives through to " << other.name << "!\n";
                        strike(attacker, other, Config::PIERCE_THROUGH_POWER, afterDefend);
                        break;   // only the one enemy behind
                    }
        }
        else
        {
            // The normal single hit everyone else uses.
            damageReceived += strike(attacker, target, 100, afterDefend);

            // Quick Draw: sometimes a second arrow follows at half power.
            if (atkAbility == Ability::QuickDraw && target.isAlive()
                && percentChance(Config::QUICK_DRAW_CHANCE))
            {
                cout << "\nA second arrow flies!\n";
                damageReceived += strike(attacker, target, Config::QUICK_DRAW_POWER, afterDefend);
            }
        }

        // Heavy Draw's price: the next turn is spent recovering.
        if (atkAbility == Ability::HeavyDraw)
            attacker.mustRecover = true;

        // Riposte: hitting a defending swordsman earns a counter-cut -
        // half of the damage the defender ACTUALLY received. Attack 20
        // but only 6 got through the guard? The riposte is 3, not 10.
        if (target.defending && defAbility == Ability::Riposte
            && target.isAlive() && attacker.isAlive())
        {
            int counter = std::max(damageReceived * Config::RIPOSTE_POWER / 100,
                                   Config::MIN_DAMAGE);

            attacker.hp = std::max(attacker.hp - counter, 0);
            cout << "\n" << target.name << " ripostes for " << counter << " damage!\n"
                 << attacker.name << " Hp: " << attacker.hp
                 << " / " << attacker.maxHp << "\n";
        }

        cout << "\n";
        waitForKey();
    }

    // ---------------- Healing ----------------

    // Heal is only legal when it would actually do something.
    bool canUseHeal(const Combatant& c)
    {
        return c.mp >= Config::HEAL_COST && c.hp < c.maxHp;
    }

    void doHeal(Combatant& c)
    {
        c.mp -= Config::HEAL_COST;
        c.hp = std::min(c.hp + Config::HEAL_AMOUNT, c.maxHp);  // no overheal

        cout << "\n" << c.name << " heals!\n"
             << "Hp: " << c.hp << " / " << c.maxHp << "\n"
             << "Mp: " << c.mp << " / " << c.maxMp << "\n\n";
        waitForKey();
    }

    // Lowest hp fraction among the living - who needs the medic most.
    // Compares hp/maxHp without floats: a/b < c/d  <=>  a*d < c*b.
    Combatant* mostWounded(std::vector<Combatant>& group)
    {
        Combatant* worst = nullptr;
        for (Combatant& e : group)
        {
            if (!e.isAlive() || e.hp >= e.maxHp)
                continue;   // dead or unhurt - not a patient

            if (!worst || e.hp * worst->maxHp < worst->hp * e.maxHp)
                worst = &e;
        }
        return worst;
    }

    // ---------------- Status effects ----------------

    // Burn ticks at the start of the burning combatant's turn:
    // flat damage that ignores Def and Defend, for a few turns.
    void tickBurn(Combatant& c)
    {
        if (c.burnTurns <= 0)
            return;

        c.burnTurns -= 1;
        c.hp = std::max(c.hp - Config::BURN_DAMAGE, 0);

        cout << c.name << " takes " << Config::BURN_DAMAGE
             << " burn damage! (" << c.burnTurns << " turns of burn left)\n"
             << "Hp: " << c.hp << " / " << c.maxHp << "\n\n";
        waitForKey();
    }

    // ---------------- Turn order: the tick gauge ----------------

    // How fast a combatant's gauge fills each tick. This is just their
    // Spd stat - except Quick Draw archers, who fill 20% faster.
    int effectiveSpeed(const Combatant& c)
    {
        int speed = c.speed;
        if (c.ability == Ability::QuickDraw)
            speed += speed * Config::QUICK_DRAW_FILL / 100;

        return std::max(speed, 1);   // nobody can be stuck at 0 forever
    }

    // Scans the field for a full gauge: the highest gauge wins, and
    // the player wins ties (checked first, beaten only by MORE).
    // Returns nullptr if nobody is ready yet.
    Combatant* findReady(Combatant& player, std::vector<Combatant>& enemies)
    {
        Combatant* best = nullptr;

        if (player.gauge >= Config::GAUGE_FULL)
            best = &player;

        for (Combatant& e : enemies)
            if (e.isAlive() && e.gauge >= Config::GAUGE_FULL
                && (!best || e.gauge > best->gauge))
                best = &e;

        return best;
    }

    // The whole turn order system: every living fighter's gauge grows
    // by their Spd each tick, and whoever fills first acts. With a
    // pack, this is a real race - two enemies can easily both move
    // between your turns.
    Combatant* advanceToNextTurn(Combatant& player, std::vector<Combatant>& enemies)
    {
        while (true)
        {
            if (Combatant* ready = findReady(player, enemies))
                return ready;

            player.gauge += effectiveSpeed(player);
            for (Combatant& e : enemies)
                if (e.isAlive())
                    e.gauge += effectiveSpeed(e);
        }
    }

    // Shown on every player turn: simulates the gauge race into the
    // future - on COPIES, nothing real changes - so the player can see
    // the full order of the next few turns.
    void printTurnPreview(const Combatant& player, const std::vector<Combatant>& enemies)
    {
        // Local copies of everyone still standing. The player is
        // acting right now, so their simulated gauge restarts at 0.
        struct Racer { const Combatant* who; int gauge; int speed; };
        std::vector<Racer> racers;

        racers.push_back({ &player, 0, effectiveSpeed(player) });
        for (const Combatant& e : enemies)
            if (e.isAlive())
                racers.push_back({ &e, e.gauge, effectiveSpeed(e) });

        cout << "Turn order after you: ";

        for (int shown = 0; shown < Config::PREVIEW_LENGTH; ++shown)
        {
            // Race until someone (simulated) fills up. The player is
            // racers[0] and only beaten by a STRICTLY higher gauge,
            // so ties go to the player - same rule as the real race.
            Racer* next = nullptr;
            while (!next)
            {
                for (Racer& r : racers)
                    if (r.gauge >= Config::GAUGE_FULL
                        && (!next || r.gauge > next->gauge))
                        next = &r;

                if (!next)
                    for (Racer& r : racers)
                        r.gauge += r.speed;
            }

            if (shown > 0)
                cout << " -> ";
            cout << next->who->name;

            next->gauge = 0;   // they took their simulated turn
        }

        cout << "\n\n";
    }

    // ---------------- Choosing actions ----------------

    // One compact line so the player always sees the field at a
    // glance: "Knight: 12/26 hp | Sniper: 31/31 hp"
    void printEnemyLine(const std::vector<Combatant>& enemies)
    {
        bool first = true;
        for (const Combatant& e : enemies)
        {
            if (!e.isAlive())
                continue;

            if (!first)
                cout << " | ";
            cout << e.name << ": " << e.hp << "/" << e.maxHp << " hp";
            first = false;
        }
        cout << "\n";
    }

    // Which enemy takes the hit? Auto-picks when only one is left;
    // otherwise the player chooses - focus fire is the whole strategy
    // of pack fights.
    Combatant* chooseTarget(std::vector<Combatant>& enemies)
    {
        std::vector<Combatant*> alive;
        for (Combatant& e : enemies)
            if (e.isAlive())
                alive.push_back(&e);

        if (alive.size() == 1)
            return alive[0];

        std::string menu = "\nWho do you strike?\n";
        for (size_t i = 0; i < alive.size(); ++i)
            menu += std::to_string(i + 1) + ") " + alive[i]->name
                  + " (" + std::to_string(alive[i]->hp) + "/"
                  + std::to_string(alive[i]->maxHp) + " hp)\n";

        return alive[promptNumber(menu, 1, static_cast<int>(alive.size())) - 1];
    }

    // Re-prompts on an illegal choice instead of wasting the turn.
    // Players with Aimed Shot see a 4th option: Aim.
    Action playerChooseAction(const Combatant& player)
    {
        bool hasAim = (player.ability == Ability::AimedShot);

        std::string menu =
            "Choose your action:\n"
            "1) Attack\n"
            "2) Heal " + std::to_string(Config::HEAL_AMOUNT) +
            " hp (" + std::to_string(Config::HEAL_COST) + " mp)\n"
            "3) Defend\n";
        if (hasAim)
            menu += "4) Aim (next attack is a guaranteed critical)\n";

        while (true)
        {
            int choice = promptNumber(menu, 1, hasAim ? 4 : 3);

            if (choice == 2 && !canUseHeal(player))
            {
                if (player.mp < Config::HEAL_COST)
                    cout << "\nNot enough Mp. Pick another action.\n\n";
                else
                    cout << "\nAlready at full Hp. Pick another action.\n\n";
                continue;
            }

            // Aiming twice in a row would waste a turn - re-prompt instead.
            if (choice == 4 && player.aiming)
            {
                cout << "\nYou are already aiming. Pick another action.\n\n";
                continue;
            }

            return static_cast<Action>(choice);
        }
    }

    // The AI brain. Melee/ranged (canHeal == false): 50/50 attack or
    // defend. Normal healers pick on a whim; Nightmare smart healers
    // run triage over the whole pack (see mostWounded).
    // (Not const: Heavy Draw's recovery flag is cleared here.)
    Action enemyChooseAction(Combatant& enemy, std::vector<Combatant>& allies)
    {
        // A Heavy Draw archer that just fired must spend this turn
        // recovering - it guards instead of shooting.
        if (enemy.mustRecover)
        {
            enemy.mustRecover = false;
            return Action::Defend;
        }

        if (enemy.canHeal)
        {
            if (enemy.smartHealer)
            {
                // Nightmare triage: heal when ANY living pack member
                // (itself included) is badly hurt and there's mp.
                Combatant* worst = mostWounded(allies);
                if (worst && enemy.mp >= Config::HEAL_COST
                    && worst->hp * 100 <= worst->maxHp * Config::NIGHTMARE_HEAL_AT)
                    return Action::Heal;
            }
            else if (canUseHeal(enemy))
            {
                // Normal healers pick on a whim, like always.
                switch (randRange(1, 3))
                {
                case 1:  return Action::Attack;
                case 2:  return Action::Heal;
                default: return Action::Defend;
                }
            }
        }

        return percentChance(50) ? Action::Attack : Action::Defend;
    }

    // target is only used for Attack; aoePool only matters for the
    // player's Tome (the Wind gust needs to see the whole pack).
    void performAction(Combatant& actor, Combatant* target, Action action,
                       std::vector<Combatant>* aoePool = nullptr)
    {
        // Remember whether the actor was guarding BEFORE this action
        // clears the stance - Set Stance pays a bonus for attacking
        // straight out of a Defend.
        bool afterDefend = actor.defending;
        actor.defending = false;

        switch (action)
        {
        case Action::Attack:
            doAttack(actor, *target, afterDefend, aoePool);
            break;

        case Action::Heal:
            doHeal(actor);
            break;

        case Action::Defend:
            actor.defending = true;
            cout << "\n" << actor.name << " assumes a defensive stance.\n\n";
            waitForKey();
            break;

        case Action::Aim:
            actor.aiming = true;
            cout << "\n" << actor.name << " takes aim...\n\n";
            waitForKey();
            break;
        }
    }

    // ---------------- Defeat bookkeeping ----------------

    bool noneAlive(const std::vector<Combatant>& enemies)
    {
        for (const Combatant& e : enemies)
            if (e.isAlive())
                return false;
        return true;
    }

    // An enemy's hp hit 0: knock off a health bar. Regular enemies
    // (1 bar) are simply defeated; bosses refill and may phase-shift.
    void handleEnemyDown(Combatant& enemy)
    {
        enemy.healthBars -= 1;

        if (enemy.healthBars <= 0)
        {
            cout << "\n" << enemy.name << " defeated!\n\n";
            waitForKey();
            return;
        }

        cout << "\nYou took away a health bar!\n"
             << "Health bars left: " << enemy.healthBars << "\n";
        enemy.hp = enemy.maxHp;

        // The secret boss changes its whole fighting style per bar.
        if (enemy.ability == Ability::PhaseShift)
            cout << "\n" << enemy.name << " rewrites the rules! It now uses "
                 << abilityName(effectiveAbility(enemy)) << "...\n";

        cout << "\n";
        waitForKey();
    }

    // Wildfire: the player's Ignite doesn't just burn one enemy - when
    // a burning enemy falls, the flames leap to another. Turns Ignite
    // into a chain in pack fights without touching the burn numbers.
    // Gated on the player actually having Ignite (an ElementalRoll
    // burn, or any other source, does not spread).
    void spreadWildfire(const Combatant& player, std::vector<Combatant>& enemies)
    {
        if (player.ability != Ability::Ignite)
            return;

        for (Combatant& e : enemies)
            if (e.isAlive() && e.burnTurns <= 0)   // find an unburnt survivor
            {
                e.burnTurns = Config::BURN_DURATION;
                cout << "\nThe flames leap from the fallen - "
                     << e.name << " catches fire!\n\n";
                waitForKey();
                return;   // one jump per death
            }
    }

    // Boss+bodyguard synergy: a boss hits harder while its bodyguard
    // still stands, so the player must choose who to kill first -
    // drop the guard to weaken the boss, or race the boss down.
    // Recomputed every turn so the bonus vanishes the instant the
    // guard falls. bonusDamagePct is 0 for everyone with no guard.
    void updateBossEmpowerment(std::vector<Combatant>& enemies)
    {
        bool guardAlive = false;
        for (const Combatant& e : enemies)
            if (e.bodyguard && e.isAlive())
                guardAlive = true;

        for (Combatant& e : enemies)
            if (e.healthBars > 1)   // the boss (regular enemies have 1 bar)
                e.bonusDamagePct = guardAlive ? Config::BOSS_GUARD_BONUS : 0;
    }
}

BattleResult battle(Combatant& player, std::vector<Combatant>& enemies, int& playerTurns)
{
    cout << "\n";
    if (enemies.size() > 1)
    {
        cout << "They come at you together!\n\n";
        beat();
    }
    for (Combatant& e : enemies)
        printStats(e);

    // Warn the player about the boss+bodyguard bond so the kill-order
    // choice is informed, not a surprise.
    for (const Combatant& e : enemies)
        if (e.bodyguard)
        {
            cout << "The boss draws power from its bodyguard - it strikes harder\n"
                 << "while the guard still stands. Choose your targets well.\n\n";
            break;
        }
    waitForKey();

    // Fresh gauges every fight. Quick Draw archers literally draw
    // quicker: they start the battle already half-charged.
    player.gauge = (player.ability == Ability::QuickDraw)
        ? Config::QUICK_DRAW_START : 0;
    for (Combatant& e : enemies)
        e.gauge = 0;

    while (true)
    {
        // Refresh the boss's bodyguard bonus before anyone acts, so it
        // reflects whether the guard is still alive right now.
        updateBossEmpowerment(enemies);

        // Let the gauges race; the winner acts now.
        Combatant* actor = advanceToNextTurn(player, enemies);
        actor->gauge = 0;   // the full gauge is spent on taking this turn
        bool playersTurn = (actor == &player);

        // A clear banner per turn so pack fights stay readable -
        // you always know whose move you're watching.
        if (playersTurn)
            cout << "\n================ YOUR TURN ================\n\n";
        else
            cout << "\n---------------- " << actor->name
                 << "'s turn ----------------\n\n";
        beat();

        // Burn ticks at the start of the burning fighter's turn and
        // can defeat them before they even get to act.
        tickBurn(*actor);

        if (!actor->isAlive())
        {
            if (playersTurn)
            {
                cout << "\nThe burn finished you off!\nYour Hp hit 0!\n\n";
                waitForKey();
                return BattleResult::Lost;
            }

            // The flames stripped this enemy's bar; if bars remain it
            // refills, but its turn is lost either way. It died BURNING
            // (the burn is what killed it), so Wildfire can leap onward.
            handleEnemyDown(*actor);
            if (actor->healthBars <= 0)
                spreadWildfire(player, enemies);
            if (noneAlive(enemies))
                return BattleResult::Won;
        }
        else if (playersTurn)
        {
            playerTurns += 1;   // every turn spent costs a little score

            // Your own condition, always in sight while choosing -
            // no more guessing whether it's time to heal.
            cout << player.name << ": " << player.hp << "/" << player.maxHp
                 << " hp | " << player.mp << "/" << player.maxMp << " mp\n";
            printEnemyLine(enemies);
            printTurnPreview(player, enemies);

            Action action = playerChooseAction(player);

            // Only Attack needs a target - and the whole pack rides
            // along so the Tome's Wind gust can sweep everyone.
            Combatant* target =
                (action == Action::Attack) ? chooseTarget(enemies) : nullptr;
            performAction(player, target, action, &enemies);
        }
        else
        {
            Action action = enemyChooseAction(*actor, enemies);

            // Nightmare triage: the heal goes to whichever pack member
            // needs it most - not automatically to the caster.
            if (action == Action::Heal && actor->smartHealer)
            {
                actor->defending = false;
                Combatant* patient = mostWounded(enemies);
                doHeal(patient ? *patient : *actor);
            }
            else
            {
                performAction(*actor, &player, action);
            }
        }

        // Sweep the field: anyone dropped to 0 hp this turn loses a
        // health bar (healthBars > 0 guards against re-processing
        // enemies that were already fully defeated earlier).
        for (Combatant& e : enemies)
            if (!e.isAlive() && e.healthBars > 0)
            {
                bool wasBurning = e.burnTurns > 0;   // capture before handling
                bool wasGuard   = e.bodyguard;
                handleEnemyDown(e);

                // A fully-defeated burning enemy spreads Wildfire.
                if (e.healthBars <= 0 && wasBurning)
                    spreadWildfire(player, enemies);

                // When the bodyguard falls, the boss loses its edge.
                if (e.healthBars <= 0 && wasGuard)
                {
                    cout << "\nWith its guardian gone, the boss's fury wanes!\n\n";
                    waitForKey();
                }
            }

        if (noneAlive(enemies))
            return BattleResult::Won;

        if (!player.isAlive())
        {
            cout << "\nYour Hp hit 0!\n\n";
            waitForKey();
            return BattleResult::Lost;
        }
    }
}
