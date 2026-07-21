#pragma once
#include "difficulty.h"
#include <string>

// One row on the high-score board: who scored it, and with what.
// Only WINNING runs become entries, so every row has a defeated boss.
struct ScoreEntry
{
    int score = 0;
    std::string name;       // the hero's chosen name
    std::string weapon;     // e.g. "Axe"
    std::string ability;    // e.g. "Overwhelm"
    std::string boss;       // the final boss this run defeated
    std::string difficulty; // "Squire" / "Guardian" / "Nightmare"
};

// Turns a winning run into points. Wins always earn the round points
// and boss bonus - the spread between runs comes from hp left, turns
// taken, the secret boss, and the difficulty multiplier at the end.
// Numbers live in config.h.
int computeScore(bool secretBoss, int hpPercent, int turnsTaken, Difficulty difficulty);

// Adds a winning run to its difficulty's board: load the file, insert
// this entry, keep the best 10 PER DIFFICULTY, save, then print that
// difficulty's hall with the new run marked.
void recordHighScore(ScoreEntry entry);

// Prints one difficulty's hall without adding anything (shown after
// losses, so the player still sees what they're chasing).
void showHighScores(Difficulty difficulty);
