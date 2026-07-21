#pragma once
#include <string>

// The three difficulty tiers, chosen at the start of every run.
// The numbers each tier applies live in config.h; enemies get the
// stat/hp multipliers in the factories, and the score multiplier is
// applied when a winning run is scored - harder runs are worth more.
enum class Difficulty
{
    Squire    = 1,   // enemies weaker, score halved
    Guardian  = 2,   // the intended trial, score unchanged
    Nightmare = 3,   // enemies stronger AND heal wisely, score doubled
};

// Display name for menus and the high-score board.
inline std::string difficultyName(Difficulty d)
{
    switch (d)
    {
    case Difficulty::Squire:    return "Squire";
    case Difficulty::Nightmare: return "Nightmare";
    default:                    return "Guardian";
    }
}
