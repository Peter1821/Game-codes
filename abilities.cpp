#include "abilities.h"
#include "combatant.h"
#include "config.h"
#include "ui.h"

#include <iostream>

using std::cout;

namespace
{
    // The 5 player weapons and the 3 abilities each one offers.
    // These are parallel arrays: WEAPON_CHOICES[1] is the Axe, so
    // ABILITY_CHOICES[1] holds the three Axe abilities.
    const std::string WEAPON_CHOICES[5] = { "Sword", "Axe", "Lance", "Bow", "Tome" };

    const Ability ABILITY_CHOICES[5][3] =
    {
        { Ability::Riposte,   Ability::Precision,    Ability::BalancedEdge },
        { Ability::Overwhelm, Ability::ArmorCrusher, Ability::Reckless     },
        { Ability::Piercing,  Ability::SetStance,    Ability::FirstBlood   },
        { Ability::QuickDraw, Ability::AimedShot,    Ability::Evasive      },
        { Ability::Ignite,    Ability::Siphon,       Ability::ElementalRoll},
    };
}

std::string abilityName(Ability a)
{
    switch (a)
    {
    case Ability::Riposte:       return "Riposte";
    case Ability::Precision:     return "Precision";
    case Ability::BalancedEdge:  return "Balanced Edge";
    case Ability::Overwhelm:     return "Overwhelm";
    case Ability::ArmorCrusher:  return "Armor Crusher";
    case Ability::Reckless:      return "Reckless";
    case Ability::Piercing:      return "Piercing";
    case Ability::SetStance:     return "Set Stance";
    case Ability::FirstBlood:    return "First Blood";
    case Ability::QuickDraw:     return "Quick Draw";
    case Ability::AimedShot:     return "Aimed Shot";
    case Ability::Evasive:       return "Evasive";
    case Ability::Ignite:        return "Ignite";
    case Ability::Siphon:        return "Siphon";
    case Ability::ElementalRoll: return "Elemental Roll";
    case Ability::DoubleHit:     return "Double Hit";
    case Ability::HeavyDraw:     return "Heavy Draw";
    case Ability::StunStrike:    return "Stun Strike";
    case Ability::Lifesteal:     return "Lifesteal";
    case Ability::ManaBurn:      return "Mana Burn";
    case Ability::PhaseShift:    return "Phase Shift";
    default:                     return "None";
    }
}

std::string abilityDescription(Ability a)
{
    switch (a)
    {
    case Ability::Riposte:       return "When you Defend and get hit, counter for half the damage received.";
    case Ability::Precision:     return "+10% critical hit chance.";
    case Ability::BalancedEdge:  return "+2 Def and +2 mDef.";
    case Ability::Overwhelm:     return "Crits deal x2. +5% crit chance per turn without one.";
    case Ability::ArmorCrusher:  return "Each hit permanently lowers enemy Def by 2.";
    case Ability::Reckless:      return "Cleave ALL enemies (+30% damage), but take +15% damage.";
    case Ability::Piercing:      return "Ignore half of enemy Def, pierce Defend, and hit the enemy behind.";
    case Ability::SetStance:     return "+50% damage when attacking right after you Defend.";
    case Ability::FirstBlood:    return "+50% damage while the enemy is above 75% Hp.";
    case Ability::QuickDraw:     return "Start fights half-charged, act 20% more often, 20% chance of a second arrow.";
    case Ability::AimedShot:     return "New action: Aim. Your next attack is a guaranteed crit.";
    case Ability::Evasive:       return "15% chance to fully dodge enemy attacks.";
    case Ability::Ignite:        return "Attacks burn (3/turn for 3 turns). Fire leaps on when a burning foe falls.";
    case Ability::Siphon:        return "Restore 3 Mp with every hit.";
    case Ability::ElementalRoll: return "Each attack randomly casts Fire, Wind, or Thunder.";
    case Ability::DoubleHit:     return "Strikes twice with lighter blows.";
    case Ability::HeavyDraw:     return "Devastating shots, but must recover afterwards.";
    case Ability::StunStrike:    return "Attacks may Stun, emptying your turn gauge.";
    case Ability::Lifesteal:     return "Heals from the damage it deals.";
    case Ability::ManaBurn:      return "Attacks also drain your Mp.";
    case Ability::PhaseShift:    return "Rewrites its power with every health bar.";
    default:                     return "No special effect.";
    }
}

Ability effectiveAbility(const Combatant& c)
{
    if (c.ability != Ability::PhaseShift)
        return c.ability;

    // The First Pen fights differently on every health bar:
    // it burns you on the first bar, drains your life on the second,
    // and tries to stun you on the last one.
    switch (c.healthBars)
    {
    case 3:  return Ability::Ignite;
    case 2:  return Ability::Lifesteal;
    default: return Ability::StunStrike;
    }
}

void chooseWeaponAndAbility(Combatant& player)
{
    // Build the weapon menu text, then let promptNumber() handle the
    // asking and re-asking until the input is valid.
    std::string weaponMenu = "Choose your weapon:\n";
    for (int i = 0; i < 5; ++i)
        weaponMenu += std::to_string(i + 1) + ") " + WEAPON_CHOICES[i] + "\n";

    int w = promptNumber(weaponMenu, 1, 5) - 1;   // -1: menu is 1-5, array is 0-4

    player.weapon    = WEAPON_CHOICES[w];
    player.usesMagic = (player.weapon == "Tome"); // the Tome fights with mAtk vs mDef

    // Same idea for the ability menu: list this weapon's 3 choices
    // with a short description of what each one does.
    std::string abilityMenu = "\nChoose your " + player.weapon + "'s ability:\n";
    for (int i = 0; i < 3; ++i)
    {
        Ability a = ABILITY_CHOICES[w][i];
        abilityMenu += std::to_string(i + 1) + ") " + abilityName(a)
                     + " - " + abilityDescription(a) + "\n";
    }

    player.ability = ABILITY_CHOICES[w][promptNumber(abilityMenu, 1, 3) - 1];

    // Balanced Edge is a flat stat boost, so it applies once, right
    // here - it never needs to be checked during combat.
    if (player.ability == Ability::BalancedEdge)
    {
        player.defense += Config::BALANCED_EDGE_BONUS;
        player.mDef    += Config::BALANCED_EDGE_BONUS;
    }

    cout << "\nYou wield the " << player.weapon
         << " with " << abilityName(player.ability) << "!\n\n";
    waitForKey();
}
