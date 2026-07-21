#pragma once
#include "combatant.h"
#include "difficulty.h"
#include <vector>

// Each factory rolls random stats and returns a filled Combatant.
// These are your "DataTable rows": adding a new enemy type later is
// one new function here - zero changes to combat code.

Combatant makePlayer();
Combatant makeMeleeEnemy();
Combatant makeRangedEnemy();
Combatant makeMagicEnemy();
Combatant makeBoss();
Combatant makeSecretBoss();

// Builds the whole enemy pack for the given round (0-based): rolls
// the formation, scales pack members down (groups win on action
// economy, not raw stats), then applies the difficulty multipliers.
// Round 1 is a solo fight; later rounds bring pairs and trios. The
// boss fights alone - except on Nightmare, where he brings a
// bodyguard. The secret boss ALWAYS fights alone.
std::vector<Combatant> makeEnemiesForRound(int round, bool secretBoss, Difficulty difficulty);
