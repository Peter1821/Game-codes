#pragma once

// All game tuning numbers live here.
// Rebalancing the game = editing this file only.
namespace Config
{
    // Combat
    inline constexpr int    CRIT_CHANCE = 25;   // percent chance to crit
    inline constexpr double CRIT_MULT   = 1.5;  // crit damage multiplier
    inline constexpr int    MIN_DAMAGE  = 1;    // absolute floor for any landed hit
    inline constexpr int    MIN_DAMAGE_DIV = 8; // the floor also scales: at least atk / 8,
                                                // so high attack always chips through armor

    // Healing
    inline constexpr int HEAL_AMOUNT = 20;
    inline constexpr int HEAL_COST   = 5;       // mp cost

    // Progression: each level costs more exp than the last.
    // Level 1 -> 2 costs 30, and every level after adds 15 more
    // (30, 45, 60, 75...). Enemy exp rewards grow by round to match,
    // so later fights still pay for later levels.
    inline constexpr int EXP_BASE   = 30;   // cost of the first level up
    inline constexpr int EXP_GROWTH = 15;   // extra cost added per level

    // Exp needed to go from `level` to `level + 1`.
    inline constexpr int expNeeded(int level)
    {
        return EXP_BASE + (level - 1) * EXP_GROWTH;
    }

    // Game flow
    inline constexpr int TOTAL_ROUNDS       = 4;
    inline constexpr int SECRET_BOSS_CHANCE = 10; // percent

    // UI pacing (milliseconds). Both are skipped automatically when
    // output is piped to a file, so tests and logs stay fast.
    inline constexpr int BEAT_MS = 900;  // pause after combat events land
    inline constexpr int LINE_MS = 700;  // per-line delay in slow narrative text

    // Status effects
    inline constexpr int BURN_DAMAGE   = 3;   // hp lost each turn while burning
    inline constexpr int BURN_DURATION = 3;   // how many turns a fresh burn lasts
    inline constexpr int STUN_CHANCE   = 20;  // percent chance stun attacks land

    // Turn order (the tick gauge)
    inline constexpr int GAUGE_FULL     = 100; // the gauge everyone races to fill
    inline constexpr int PREVIEW_LENGTH = 6;   // max turns shown in the preview

    // Difficulty tiers (percent multipliers applied to every enemy)
    inline constexpr int SQUIRE_STAT_PCT    = 80;  // Squire enemies: -20% stats
    inline constexpr int SQUIRE_HP_PCT      = 90;  //                 -10% hp
    inline constexpr int SQUIRE_SCORE_PCT   = 50;  //                 half score
    inline constexpr int NIGHTMARE_STAT_PCT = 120; // Nightmare enemies: +20% stats
    inline constexpr int NIGHTMARE_HP_PCT   = 125; //                    +25% hp
    inline constexpr int NIGHTMARE_SCORE_PCT= 200; //                    double score
    inline constexpr int NIGHTMARE_HEAL_AT  = 40;  // smart healers heal below this hp %

    // Enemy packs (multiple enemies per round).
    // Two full-strength enemies aren't twice as hard - they're nearly
    // three times as hard (double the turns, same player damage) - so
    // pack members are scaled down. Bosses are never scaled.
    inline constexpr int DUO_STAT_PCT       = 75;  // each member of a pair
    inline constexpr int TRIO_STAT_PCT      = 60;  // each member of a trio
    inline constexpr int BODYGUARD_PCT      = 60;  // the Nightmare boss's minion
    inline constexpr int BOSS_GUARD_BONUS   = 25;  // boss deals +this% while its bodyguard lives
    inline constexpr int PACK_EXP_PCT       = 60;  // pack members pay less exp each
    inline constexpr int TRIO_CHANCE        = 30;  // round 3: chance the duo becomes a trio
    inline constexpr int ARCHER_PAIR_CHANCE = 50;  // round 2: archer pair vs archer + guard

    // High scores (winning runs only)
    inline constexpr int SCORE_PER_ROUND    = 100; // per round cleared
    inline constexpr int SCORE_BOSS_BONUS   = 150; // for felling the final boss
    inline constexpr int SCORE_SECRET_BONUS = 400; // the rare secret boss pays extra
    inline constexpr int SCORE_PER_HP       = 1;   // per % of hp you finish with
    inline constexpr int SCORE_TURN_PENALTY = 2;   // per player turn taken
    inline constexpr int HIGH_SCORE_ENTRIES = 10;  // how many rows the board keeps

    // Weapon abilities - player choices
    inline constexpr int    RIPOSTE_POWER        = 50;  // counter returns this % of the damage received
    inline constexpr int    PRECISION_CRIT_BONUS = 10;  // extra crit %
    inline constexpr int    BALANCED_EDGE_BONUS  = 2;   // added to Def and mDef once
    inline constexpr double OVERWHELM_CRIT_MULT  = 2.0; // replaces CRIT_MULT for Overwhelm
    inline constexpr int    OVERWHELM_STACK      = 5;   // crit % gained per turn without a crit
    inline constexpr int    ARMOR_CRUSH_AMOUNT   = 2;   // Def shaved off per hit
    inline constexpr int    RECKLESS_DEALT       = 30;  // % extra damage dealt
    inline constexpr int    RECKLESS_TAKEN       = 15;  // % extra damage received
    inline constexpr int    CLEAVE_POWER         = 60;  // Reckless cleave: other enemies take this %
    inline constexpr int    PIERCE_THROUGH_POWER = 50;  // Piercing lance: the enemy behind takes this %
    inline constexpr int    SET_STANCE_BONUS     = 50;  // % bonus attacking right after Defend
    inline constexpr int    FIRST_BLOOD_BONUS    = 50;  // % bonus while enemy is healthy
    inline constexpr int    FIRST_BLOOD_HP       = 75;  // "healthy" = above this % of max hp
    inline constexpr int    QUICK_DRAW_CHANCE    = 20;  // % chance of the second arrow
    inline constexpr int    QUICK_DRAW_POWER     = 50;  // second arrow damage %
    inline constexpr int    QUICK_DRAW_START     = 50;  // gauge pre-filled at battle start
    inline constexpr int    QUICK_DRAW_FILL      = 20;  // % faster gauge fill
    inline constexpr int    EVASIVE_CHANCE       = 15;  // % chance to dodge completely
    inline constexpr int    SIPHON_MP            = 3;   // mp restored per hit

    // Weapon abilities - enemies and bosses
    inline constexpr int DOUBLE_HIT_POWER  = 60;  // each of the two hits deals this %
    inline constexpr int HEAVY_DRAW_BONUS  = 50;  // % extra damage on the big shot
    inline constexpr int LIFESTEAL_PERCENT = 30;  // % of damage dealt healed back
    inline constexpr int MANA_BURN_AMOUNT  = 5;   // mp drained per hit
}
