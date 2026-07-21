#include "factories.h"
#include "abilities.h"
#include "config.h"
#include "rng.h"

namespace
{
    const std::string MELEE_NAMES[3]    = { "Knight", "Bandit", "Paladin" };
    const std::string MELEE_WEAPONS[3]  = { "Sword", "Axe", "Lance" };

    const std::string RANGED_NAMES[3]   = { "Sniper", "Archer", "Archer Paladin" };
    const std::string RANGED_WEAPONS[3] = { "Bow", "Short Bow", "Long Bow" };

    const std::string MAGIC_NAMES[3]    = { "Mage", "Arcmage", "Sage" };
    const std::string MAGIC_WEAPONS[3]  = { "Fire", "Wind", "Thunder" };

    const std::string BOSS_NAMES[2]     = { "The Former Hero", "The Ancient One" };
    const std::string BOSS_WEAPONS[2]   = { "The Dark Pen", "Forbidden Tome" };

    // Each enemy weapon comes with a fixed ability. These arrays run
    // parallel to the weapon arrays above: MELEE_WEAPONS[0] is the
    // Sword, so MELEE_ABILITIES[0] is what an enemy Sword does.
    const Ability MELEE_ABILITIES[3]  = { Ability::Riposte,            // Sword counters
                                          Ability::Overwhelm,          // Axe crits harder
                                          Ability::Piercing };         // Lance pierces Defend

    const Ability RANGED_ABILITIES[3] = { Ability::None,               // plain Bow: the baseline
                                          Ability::DoubleHit,          // Short Bow: two weak hits
                                          Ability::HeavyDraw };        // Long Bow: big shot, then rest

    const Ability MAGIC_ABILITIES[3]  = { Ability::Ignite,             // Fire burns
                                          Ability::DoubleHit,          // Wind hits twice
                                          Ability::StunStrike };       // Thunder may stun

    const Ability BOSS_ABILITIES[2]   = { Ability::Lifesteal,          // The Dark Pen drains you
                                          Ability::ManaBurn };         // Forbidden Tome eats your Mp
}

Combatant makePlayer()
{
    Combatant p;
    p.name    = "Magi";
    p.hp      = randRange(30, 40);
    p.maxHp   = p.hp;
    p.mp      = 100;
    p.maxMp   = 100;

    // Tighter ranges than before (was 20-30 / 10-20): the worst roll
    // is now "slightly harder", never "this run is unwinnable".
    p.atk     = randRange(24, 30);
    p.mAtk    = randRange(24, 30);
    p.defense = randRange(12, 18);
    p.mDef    = randRange(12, 18);
    p.speed   = randRange(10, 15);   // most enemies start a bit faster than you
    p.level   = 1;
    p.exp     = 0;
    p.canHeal = true;

    // The weapon is no longer random: the player picks it, along
    // with one of that weapon's three starting abilities.
    chooseWeaponAndAbility(p);

    return p;
}

Combatant makeMeleeEnemy()
{
    Combatant e;
    // Roll the weapon ONCE and use the same index for its ability,
    // so a Sword always counters and a Lance always pierces.
    int w = randRange(0, 2);

    e.name      = MELEE_NAMES[randRange(0, 2)];
    e.weapon    = MELEE_WEAPONS[w];
    e.ability   = MELEE_ABILITIES[w];
    e.hp        = randRange(30, 40) + 5;    // +5 melee toughness bonus
    e.maxHp     = e.hp;
    e.atk       = randRange(22, 28);        // tightened (was 20-30)
    e.defense   = randRange(10, 15);        // tightened (was 10-20) so the
                                            // player always deals real damage
    e.mDef      = randRange(5, 15);
    e.speed     = randRange(8, 12);    // slowest enemy tier: heavy armor
    e.expReward = randRange(30, 40);   // round-1 pay: covers the cheap early levels
    e.level     = 5;
    return e;
}

Combatant makeRangedEnemy()
{
    Combatant e;
    // One roll decides both the bow and what that bow does.
    int w = randRange(0, 2);

    e.name      = RANGED_NAMES[randRange(0, 2)];
    e.weapon    = RANGED_WEAPONS[w];
    e.ability   = RANGED_ABILITIES[w];
    e.hp        = randRange(40, 50);
    e.maxHp     = e.hp;
    e.atk       = randRange(35, 40);
    e.defense   = randRange(15, 25);
    e.mDef      = randRange(15, 25);
    e.speed     = randRange(14, 18);   // fast - that's an archer's thing
    e.expReward = randRange(45, 60);   // round-2 pay: levels cost more by now
    e.level     = 10;
    return e;
}

Combatant makeMagicEnemy()
{
    Combatant e;
    // One roll decides both the element and its status effect.
    int w = randRange(0, 2);

    e.name      = MAGIC_NAMES[randRange(0, 2)];
    e.weapon    = MAGIC_WEAPONS[w];
    e.ability   = MAGIC_ABILITIES[w];
    e.hp        = randRange(50, 60);
    e.maxHp     = e.hp;
    e.mp        = 30;
    e.maxMp     = 30;
    e.mAtk      = randRange(40, 50);
    e.defense   = randRange(20, 25);
    e.mDef      = randRange(30, 35);
    e.speed     = randRange(16, 20);   // fastest regular enemy tier
    e.expReward = randRange(60, 80);   // round-3 pay: keeps pace with the rising curve
    e.level     = randRange(1, 20);
    e.usesMagic = true;
    e.canHeal   = true;
    return e;
}

Combatant makeBoss()
{
    Combatant b;
    int weaponRoll = randRange(0, 1);

    b.name       = BOSS_NAMES[randRange(0, 1)];
    b.weapon     = BOSS_WEAPONS[weaponRoll];
    b.ability    = BOSS_ABILITIES[weaponRoll];   // Dark Pen drains Hp, Tome drains Mp
    b.hp         = randRange(60, 70);
    b.maxHp      = b.hp;
    b.mp         = 40;
    b.maxMp      = 40;

    // Boss rework: the fight's length comes from TWO HEALTH BARS and
    // its ability, not from one-shotting the player or being an
    // unbreakable wall. Attack (was 40-50) leaves room to survive
    // without heal-locking; defense (was 35-40) lets a leveled
    // player's hits actually land.
    b.atk        = randRange(38, 44);
    b.mAtk       = randRange(38, 44);
    b.defense    = randRange(26, 32);
    b.mDef       = randRange(26, 32);
    b.speed      = randRange(12, 16);  // tanky, not quick - you can outpace it
    b.healthBars = 2;
    b.level      = 0;                        // 0 = hidden (adds mystery)
    b.usesMagic  = (weaponRoll == 1);        // Forbidden Tome = magic attacker
    b.canHeal    = true;
    return b;
}

Combatant makeSecretBoss()
{
    Combatant s;
    s.name       = "The Holy Pen";
    s.weapon     = "The First Pen";
    s.ability    = Ability::PhaseShift;   // changes its power with every health bar
    s.hp         = randRange(60, 70);
    s.maxHp      = s.hp;
    s.mp         = 40;
    s.maxMp      = 40;

    // Secret boss rework: mAtk 60-70 was one-shot territory - it hit
    // for 40+ into a leveled player's ~24 mDef, forcing heal-lock.
    // Its terror now comes from THREE health bars, phase-shifting
    // abilities, and the highest speed in the game - not raw numbers.
    s.mAtk       = randRange(46, 54);
    s.defense    = randRange(30, 35);
    s.mDef       = randRange(26, 32);
    s.speed      = randRange(18, 22);  // the fastest thing in the game
    s.healthBars = 3;
    s.level      = 0;
    s.usesMagic  = true;
    s.canHeal    = true;
    return s;
}

namespace
{
    // Scales every pack member down when enemies come in groups.
    // The group's real strength is action economy (more turns), so
    // members give up raw stats: 75% each in a duo, 60% in a trio.
    // Bosses keep full strength - their Nightmare bodyguard takes
    // the cut instead (60%, like a trio member).
    void applyGroupScaling(std::vector<Combatant>& pack)
    {
        if (pack.size() < 2)
            return;   // solo enemies fight at full strength

        bool hasBoss = false;
        for (const Combatant& e : pack)
            if (e.healthBars > 1)
                hasBoss = true;

        for (Combatant& e : pack)
        {
            if (e.healthBars > 1)
                continue;   // the boss is never scaled down

            int pct = hasBoss              ? Config::BODYGUARD_PCT
                    : (pack.size() == 2)   ? Config::DUO_STAT_PCT
                                           : Config::TRIO_STAT_PCT;

            e.atk     = e.atk     * pct / 100;
            e.mAtk    = e.mAtk    * pct / 100;
            e.defense = e.defense * pct / 100;
            e.mDef    = e.mDef    * pct / 100;
            e.hp      = e.hp      * pct / 100;
            e.maxHp   = e.hp;

            // Pack members also pay less exp each - a duo still pays
            // ~120% of a solo fight overall, so groups feel rewarding
            // without breaking the exp curve.
            e.expReward = e.expReward * Config::PACK_EXP_PCT / 100;
        }
    }

    // Applies the chosen difficulty to a freshly rolled enemy.
    // Percent-based, so it scales with whatever the factories rolled.
    // Speed is left alone on purpose: faster enemies would change how
    // the whole turn system feels - that's a redesign, not a difficulty.
    void applyDifficulty(Combatant& e, Difficulty difficulty)
    {
        int statPct = 100;
        int hpPct   = 100;

        if (difficulty == Difficulty::Squire)
        {
            statPct = Config::SQUIRE_STAT_PCT;
            hpPct   = Config::SQUIRE_HP_PCT;
        }
        else if (difficulty == Difficulty::Nightmare)
        {
            statPct = Config::NIGHTMARE_STAT_PCT;
            hpPct   = Config::NIGHTMARE_HP_PCT;
        }

        e.atk     = e.atk     * statPct / 100;
        e.mAtk    = e.mAtk    * statPct / 100;
        e.defense = e.defense * statPct / 100;
        e.mDef    = e.mDef    * statPct / 100;

        e.hp    = e.hp * hpPct / 100;
        e.maxHp = e.hp;

        // Nightmare enemies that can heal do it wisely: when actually
        // hurt, instead of on a random whim (see enemyChooseAction).
        if (difficulty == Difficulty::Nightmare && e.canHeal)
            e.smartHealer = true;
    }
}

std::vector<Combatant> makeEnemiesForRound(int round, bool secretBoss, Difficulty difficulty)
{
    std::vector<Combatant> pack;

    switch (round)
    {
    case 0:
        // Round 1: a single melee enemy - the tutorial fight stays 1v1.
        pack.push_back(makeMeleeEnemy());
        break;

    case 1:
        // Round 2: your first pack. An archer pair, or an archer with
        // a melee bodyguard.
        pack.push_back(makeRangedEnemy());
        pack.push_back(percentChance(Config::ARCHER_PAIR_CHANCE)
            ? makeRangedEnemy()
            : makeMeleeEnemy());

        // Two archers must not share a name ("Sniper and Sniper"
        // reads terribly and confuses the target menu) - reroll the
        // second one's name until it differs.
        while (pack[1].name == pack[0].name)
            pack[1].name = RANGED_NAMES[randRange(0, 2)];
        break;

    case 2:
        // Round 3: a mage with a melee guard - and sometimes a third.
        // (All different tiers, so their names never collide.)
        pack.push_back(makeMagicEnemy());
        pack.push_back(makeMeleeEnemy());
        if (percentChance(Config::TRIO_CHANCE))
            pack.push_back(makeRangedEnemy());
        break;

    default:
        // Round 4: the boss duel. On Nightmare (only), the regular
        // boss brings a bodyguard. The secret boss ALWAYS fights
        // alone - a 1-in-10 mythic encounter shares its stage with
        // no one.
        pack.push_back(secretBoss ? makeSecretBoss() : makeBoss());
        if (!secretBoss && difficulty == Difficulty::Nightmare)
        {
            Combatant guard = makeMeleeEnemy();
            guard.bodyguard = true;   // the boss is empowered while this one lives
            pack.push_back(guard);
        }
        break;
    }

    // Order matters: group scaling first (it reads pack size), then
    // difficulty on top - Nightmare duos are still scarier than
    // Guardian duos.
    applyGroupScaling(pack);
    for (Combatant& e : pack)
        applyDifficulty(e, difficulty);

    return pack;
}
