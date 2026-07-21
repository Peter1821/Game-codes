#pragma once
#include "abilities.h"
#include <string>

// One type for everyone: the player, regular enemies, and bosses.
// What used to be 6 different structs (Player, Enemies, Boss, Melee,
// Ranged, Magic...) is now one "parent class" that factories fill in
// with different values. Bosses are just Combatants with healthBars > 1.
struct Combatant
{
    std::string name;
    std::string weapon;
    Ability ability = Ability::None;  // this weapon's special effect

    int hp    = 0;
    int maxHp = 0;
    int mp    = 0;
    int maxMp = 0;

    int atk     = 0;
    int mAtk    = 0;
    int defense = 0;
    int mDef    = 0;
    int speed   = 0;

    int level      = 1;
    int exp        = 0;  // player only: current exp toward next level
    int expReward  = 0;  // enemy only: exp granted when defeated
    int healthBars = 1;  // bosses have more than 1

    bool usesMagic = false;  // attack with mAtk vs mDef instead of atk vs defense
    bool canHeal   = false;  // enemy AI is allowed to choose Heal
    bool smartHealer = false;// Nightmare only: heals when hurt, not on a random whim
    bool bodyguard   = false;// Nightmare boss's guard - the boss is empowered while it lives
    int  bonusDamagePct = 0; // temporary attack bonus, refreshed each turn (boss synergy)
    bool defending = false;  // halves incoming damage until this combatant's next action

    // ---- Status effect: Burn (Stun now works through the gauge below) ----
    int burnTurns = 0;       // turns of burn damage left (0 = not burning)

    // ---- Turn order: the tick gauge ----
    // Every tick adds this combatant's Spd; whoever reaches 100 first
    // takes the next turn. Faster fighters simply act more often.
    // Stun empties the gauge, forcing the victim to charge up again.
    int gauge = 0;

    // ---- Per-fight bookkeeping some abilities need ----
    int  critStacks  = 0;     // Overwhelm: +5% crit chance per stack
    bool aiming      = false; // Aimed Shot: next attack auto-crits
    bool mustRecover = false; // Heavy Draw: forced to rest after the big shot

    bool isAlive() const { return hp > 0; }
};
