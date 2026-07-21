#pragma once
#include "combatant.h"
#include <vector>

// Named states instead of magic ints and ambiguous bools.
// Aim only appears in the menu for players using Aimed Shot.
enum class Action { Attack = 1, Heal = 2, Defend = 3, Aim = 4 };
enum class BattleResult { Won, Lost };

// One battle loop for every fight in the game - now against a whole
// PACK of enemies (a solo fight is just a pack of one). Everyone,
// player and enemies alike, races the same turn gauge; the battle is
// won when every enemy is down. Multi-bar bosses are handled inside.
// playerTurns counts the player's turns across the run: fewer turns
// means a better high score, so efficiency is worth points.
BattleResult battle(Combatant& player, std::vector<Combatant>& enemies, int& playerTurns);
