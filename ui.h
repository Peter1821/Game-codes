#pragma once
#include <string>

struct Combatant;

// Waits for the user to press Enter. Portable (no system("pause")).
void waitForKey();

// Clears the console. Uses "cls" on Windows, ANSI codes elsewhere.
void clearScreen();

// Prints a combatant's stat block. Works for player, enemies, and bosses
// because they're all the same struct now. Hp shows as current / max.
void printStats(const Combatant& c);

// Shows the prompt, reads a line, and re-asks until the input is a
// whole number between min and max. Fixes the old bug where "33" or
// "12" passed validation because each character was in "123".
int promptNumber(const std::string& prompt, int min, int max);

// Shows the prompt and reads one line of text. Pressing Enter on an
// empty line returns defaultValue instead (used for the hero's name).
std::string promptLine(const std::string& prompt, const std::string& defaultValue);

// A short dramatic pause so combat events land one at a time instead
// of a whole turn printing instantly. Does nothing when output is
// piped (tests, logs) - only real players get the drama.
void beat();

// Prints text one line at a time with a small delay between lines.
// Used for narrative moments: the intro, the boss's arrival.
void printSlow(const std::string& text);
