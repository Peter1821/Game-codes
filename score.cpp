#include "score.h"
#include "config.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

#ifdef _WIN32
// NOMINMAX: Windows.h normally defines min/max macros that break
// std::max further down this file. This tells it not to.
#define NOMINMAX
#include <Windows.h>
#endif

using std::cout;

namespace
{
    // The board lives NEXT TO THE GAME EXE, not in the "current
    // directory" - those can differ! Running with F5 in Visual Studio
    // starts in the project folder, but double-clicking the exe starts
    // in the exe's folder. Without this, you'd end up with two
    // separate score boards depending on how you launched the game.
    std::string highScorePath()
    {
#ifdef _WIN32
        char exePath[MAX_PATH];
        DWORD length = GetModuleFileNameA(nullptr, exePath, MAX_PATH);

        std::string path(exePath, length);
        size_t lastSlash = path.find_last_of("\\/");
        if (lastSlash != std::string::npos)
            return path.substr(0, lastSlash + 1) + "highscores.txt";
#endif
        // Non-Windows (or something went wrong): current folder is fine.
        return "highscores.txt";
    }

    // Reads the whole board from disk. Each line looks like:
    //   850|Pit|Axe|Overwhelm|The Former Hero
    // A missing file just means an empty board (first ever run), and
    // a scrambled line is skipped instead of crashing the game -
    // never let your own save file take you down.
    std::vector<ScoreEntry> loadScores()
    {
        std::vector<ScoreEntry> scores;
        std::ifstream file(highScorePath());   // missing file: loop never runs

        std::string line;
        while (std::getline(file, line))
        {
            std::stringstream fields(line);
            ScoreEntry e;
            std::string scoreText;

            // Pull the fields apart at the '|' separators. If any
            // required field is missing, the line is malformed - skip.
            if (!std::getline(fields, scoreText, '|')) continue;
            if (!std::getline(fields, e.name,    '|')) continue;
            if (!std::getline(fields, e.weapon,  '|')) continue;
            if (!std::getline(fields, e.ability, '|')) continue;
            if (!std::getline(fields, e.boss,    '|')) continue;

            // The difficulty field arrived later - boards saved before
            // it existed simply count as Guardian (the normal trial).
            // Unknown values (hand-edited files) also become Guardian.
            if (!std::getline(fields, e.difficulty)
                || (e.difficulty != "Squire" && e.difficulty != "Guardian"
                    && e.difficulty != "Nightmare"))
                e.difficulty = "Guardian";

            try { e.score = std::stoi(scoreText); }
            catch (...) { continue; }   // score isn't a number - skip

            scores.push_back(e);
        }
        return scores;
    }

    // Writes the whole board back. This is the ONLY place the file is
    // opened for writing (the old HighScore stub's bug was opening for
    // write on startup, which erased the file every launch).
    void saveScores(const std::vector<ScoreEntry>& scores)
    {
        std::ofstream file(highScorePath());
        for (const ScoreEntry& e : scores)
            file << e.score << "|" << e.name << "|" << e.weapon
                 << "|" << e.ability << "|" << e.boss
                 << "|" << e.difficulty << "\n";
    }

    // Sorts best-first. stable_sort keeps older entries above newer
    // ones on ties - you have to BEAT the champion, not match them.
    void sortScores(std::vector<ScoreEntry>& scores)
    {
        std::stable_sort(scores.begin(), scores.end(),
            [](const ScoreEntry& a, const ScoreEntry& b) { return a.score > b.score; });
    }

    // Pulls one difficulty's rows out of the full list (order kept).
    std::vector<ScoreEntry> boardFor(const std::vector<ScoreEntry>& all,
                                     const std::string& tier)
    {
        std::vector<ScoreEntry> rows;
        for (const ScoreEntry& e : all)
            if (e.difficulty == tier)
                rows.push_back(e);
        return rows;
    }

    // Each difficulty gets its own hall, with its own reputation.
    void printHallHeader(const std::string& tier)
    {
        if (tier == "Nightmare")
            cout << "\n******* THE NIGHTMARE HALL *******\n"
                 <<   "   (only legends are written here)\n\n";
        else if (tier == "Squire")
            cout << "\n======= THE SQUIRES' HALL =======\n"
                 <<   "  (every guardian starts somewhere)\n\n";
        else
            cout << "\n====== THE GUARDIANS' HALL ======\n"
                 <<   " (the trial as it was meant to be)\n\n";
    }

    // Shown under the Squire and Guardian halls: whatever you did,
    // the Nightmare champion did it with stronger, smarter enemies.
    // That's who the REAL top player is.
    void printNightmareChampion(const std::vector<ScoreEntry>& all)
    {
        for (const ScoreEntry& e : all)   // sorted: first Nightmare row = champion
        {
            if (e.difficulty == "Nightmare")
            {
                cout << "Above this hall, a legend reigns - the Nightmare champion:\n"
                     << "   " << e.name << ": " << e.score
                     << " | Weapon: "  << e.weapon
                     << " | Ability: " << e.ability
                     << " | Boss: "    << e.boss << "\n\n";
                return;
            }
        }
        // No Nightmare winner yet? The throne is open bait.
        cout << "The Nightmare hall above this one still stands empty.\n"
             << "Its throne waits for the first legend brave enough...\n\n";
    }

    // Prints one difficulty's hall. newIndex marks which row was just
    // earned (-1 = just viewing, nothing to mark).
    void printBoard(const std::vector<ScoreEntry>& rows,
                    const std::string& tier, int newIndex)
    {
        printHallHeader(tier);

        if (rows.empty())
        {
            cout << "No scores in this hall yet - be the first!\n\n";
            return;
        }

        for (size_t i = 0; i < rows.size(); ++i)
        {
            const ScoreEntry& e = rows[i];
            cout << i + 1 << ") " << e.name << ": " << e.score
                 << " | Weapon: "  << e.weapon
                 << " | Ability: " << e.ability
                 << " | Boss: "    << e.boss;

            if (static_cast<int>(i) == newIndex)
                cout << "   <- NEW!";

            cout << "\n";
        }
        cout << "\n";
    }

    // The save format uses '|' between fields, so a '|' typed inside a
    // name would break parsing. Swap any for '/' before saving.
    void sanitize(std::string& text)
    {
        std::replace(text.begin(), text.end(), '|', '/');
    }
}

int computeScore(bool secretBoss, int hpPercent, int turnsTaken, Difficulty difficulty)
{
    int score = Config::TOTAL_ROUNDS * Config::SCORE_PER_ROUND
              + Config::SCORE_BOSS_BONUS
              + (secretBoss ? Config::SCORE_SECRET_BONUS : 0)
              + hpPercent * Config::SCORE_PER_HP
              - turnsTaken * Config::SCORE_TURN_PENALTY;

    // The difficulty multiplier comes last, so it scales the WHOLE
    // run: Squire halves it, Nightmare doubles it.
    int scorePct = 100;
    if (difficulty == Difficulty::Squire)    scorePct = Config::SQUIRE_SCORE_PCT;
    if (difficulty == Difficulty::Nightmare) scorePct = Config::NIGHTMARE_SCORE_PCT;
    score = score * scorePct / 100;

    // A very long run can't dig below zero - a win is always worth something.
    return std::max(score, 0);
}

void recordHighScore(ScoreEntry entry)
{
    sanitize(entry.name);

    std::vector<ScoreEntry> all = loadScores();
    all.push_back(entry);
    sortScores(all);

    // Cap each hall separately: the best 10 Squire runs, the best 10
    // Guardian runs, and the best 10 Nightmare runs all coexist.
    std::vector<ScoreEntry> kept;
    int squireCount = 0, guardianCount = 0, nightmareCount = 0;
    for (const ScoreEntry& e : all)
    {
        int& count = (e.difficulty == "Squire")    ? squireCount
                   : (e.difficulty == "Nightmare") ? nightmareCount
                                                   : guardianCount;
        if (count < Config::HIGH_SCORE_ENTRIES)
        {
            count += 1;
            kept.push_back(e);
        }
    }

    saveScores(kept);

    // Show only the hall this run belongs to, with the new row marked.
    // (Search by all fields: identical twin entries would just mark
    // the first, which looks the same to the player.)
    std::vector<ScoreEntry> rows = boardFor(kept, entry.difficulty);

    int newIndex = -1;
    for (size_t i = 0; i < rows.size(); ++i)
    {
        const ScoreEntry& e = rows[i];
        if (e.score == entry.score && e.name == entry.name
            && e.weapon == entry.weapon && e.ability == entry.ability
            && e.boss == entry.boss)
        {
            newIndex = static_cast<int>(i);
            break;
        }
    }

    printBoard(rows, entry.difficulty, newIndex);

    if (newIndex == 0)
    {
        if (entry.difficulty == "Nightmare")
            cout << "A new legend crowns the Nightmare hall!\n\n";
        else
            cout << "A new top score! The bards will sing of this.\n\n";
    }
    else if (newIndex < 0)
        cout << "A worthy win, but not enough to crack this hall's top "
             << Config::HIGH_SCORE_ENTRIES << ".\n\n";

    // Squire and Guardian winners get reminded who sits above them.
    if (entry.difficulty != "Nightmare")
        printNightmareChampion(kept);
}

void showHighScores(Difficulty difficulty)
{
    std::vector<ScoreEntry> all = loadScores();
    sortScores(all);   // trust nothing: the file may have been hand-edited

    std::string tier = difficultyName(difficulty);
    printBoard(boardFor(all, tier), tier, -1);

    if (tier != "Nightmare")
        printNightmareChampion(all);
}
