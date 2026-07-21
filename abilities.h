#pragma once
#include <string>

struct Combatant;

// Every weapon ability in the game, for the player, enemies, and bosses.
// The player picks one when choosing their weapon; enemies get theirs
// automatically based on which weapon they spawned with.
enum class Ability
{
    None,

    // ---- Sword choices ----
    Riposte,        // counter-attack when you Defend and get hit
    Precision,      // higher crit chance
    BalancedEdge,   // flat Def / mDef boost

    // ---- Axe choices ----
    Overwhelm,      // bigger crits, and crit chance grows until one lands
    ArmorCrusher,   // every hit permanently shaves enemy Def
    Reckless,       // cleave ALL enemies for more damage, take more damage

    // ---- Lance choices ----
    Piercing,       // half enemy Def, punches through Defend, hits the enemy behind
    SetStance,      // bonus damage when attacking right after a Defend
    FirstBlood,     // bonus damage while the enemy is still healthy

    // ---- Bow choices ----
    QuickDraw,      // head start + faster gauge + chance of a second arrow
    AimedShot,      // unlocks the Aim action: next attack auto-crits
    Evasive,        // chance to fully dodge enemy attacks

    // ---- Tome choices ----
    Ignite,         // attacks set the enemy on fire; fire spreads on a burning kill
    Siphon,         // every hit restores a little Mp
    ElementalRoll,  // each attack randomly casts Fire, Wind, or Thunder

    // ---- Enemy / boss only ----
    DoubleHit,      // Wind mages & Short Bows: two lighter hits
    HeavyDraw,      // Long Bows: a hard shot, then a turn recovering
    StunStrike,     // Thunder mages: attacks may Stun (gauge wiped)
    Lifesteal,      // The Dark Pen: heals from damage dealt
    ManaBurn,       // Forbidden Tome: attacks also drain your Mp
    PhaseShift,     // The First Pen: its ability changes every health bar
};

// Display name ("Armor Crusher") and one-line menu description.
std::string abilityName(Ability a);
std::string abilityDescription(Ability a);

// What ability a combatant is using RIGHT NOW. For everyone this is just
// their ability - except the secret boss (PhaseShift), whose answer
// depends on how many health bars it has left.
Ability effectiveAbility(const Combatant& c);

// The start-of-game menus: pick 1 of 5 weapons, then 1 of that
// weapon's 3 abilities. Fills in weapon, ability, and usesMagic.
void chooseWeaponAndAbility(Combatant& player);
