/*
Name: Holy Combat
A turn-based combat game. Beat 3 rounds of enemies to reach the final
boss - 1 of 2 possible bosses, with a low chance of a secret boss.
Stats are random, but you choose your weapon and its starting ability;
every weapon in the game (yours and theirs) has a special effect.
*/

#include "combat.h"
#include "combatant.h"
#include "config.h"
#include "difficulty.h"
#include "factories.h"
#include "rng.h"
#include "score.h"
#include "ui.h"

#include <iostream>
#include <string>
#include <vector>

using std::cout;

void intro(const std::string& heroName);
void grantExp(Combatant& player, int amount);
void levelUp(Combatant& player);

int main()
{
    bool playing = true;

    while (playing)
    {
        bool secretBoss = percentChance(Config::SECRET_BOSS_CHANCE);
        bool wonTheRun  = true;

        clearScreen();

        // Name first, so the intro can greet the hero properly
        // (and the board is more fun with real names). Enter = Magi.
        std::string heroName =
            promptLine("What's your name, guardian? (press Enter for Magi)\n", "Magi");

        intro(heroName);

        // Difficulty shapes every enemy of the run - and the score:
        // harder runs are worth more on the board.
        Difficulty difficulty = static_cast<Difficulty>(promptNumber(
            "Choose your trial:\n"
            "1) Squire    - enemies weaker (score x0.5)\n"
            "2) Guardian  - the intended trial (score x1)\n"
            "3) Nightmare - enemies stronger and heal wisely (score x2)\n",
            1, 3));
        cout << "\n";

        Combatant player = makePlayer();
        player.name = heroName;

        printStats(player);
        cout << "Exp: " << player.exp << " / "
             << Config::expNeeded(player.level) << " to next level\n\n";
        waitForKey();

        // Tracked for the high score: how many turns the whole run
        // took, and which boss fell at the end.
        int turnsTaken = 0;
        std::string bossName;

        for (int round = 0; round < Config::TOTAL_ROUNDS; ++round)
        {
            // The final round is not "round 4" - it's the whole point
            // of the run. Announce it like one.
            if (round == Config::TOTAL_ROUNDS - 1)
                printSlow("\nThe pretenders are gone.\n"
                          "The air itself grows heavy...\n\n"
                          "*** BOSS INCOMING ***\n");
            else
                cout << "\nHere comes round " << round + 1 << "!\n\n";
            waitForKey();

            // A whole pack now, not a single enemy - round 1 is a pack
            // of one, later rounds bring pairs and trios.
            std::vector<Combatant> enemies =
                makeEnemiesForRound(round, secretBoss, difficulty);

            // The return value drives the game - losing actually
            // stops the run, winning actually continues it.
            if (battle(player, enemies, turnsTaken) == BattleResult::Lost)
            {
                wonTheRun = false;
                break;
            }

            bossName = enemies[0].name;   // the pack leader; in round 4, the boss

            // The whole pack pays exp (members already pay a reduced
            // share each - see applyGroupScaling in factories.cpp).
            int expTotal = 0;
            for (const Combatant& e : enemies)
                expTotal += e.expReward;
            grantExp(player, expTotal);

            clearScreen();
            printStats(player);
            cout << "Exp: " << player.exp << " / "
             << Config::expNeeded(player.level) << " to next level\n\n";
            waitForKey();
        }

        if (wonTheRun)
        {
            cout << "\nYou defended the Holy Pen. Victory, brave "
                 << player.name << "!\n\n";

            // Only winners make the board. Score the run and show
            // where it landed.
            int hpPercent = player.maxHp > 0 ? player.hp * 100 / player.maxHp : 0;

            ScoreEntry entry;
            entry.score      = computeScore(secretBoss, hpPercent, turnsTaken, difficulty);
            entry.name       = player.name;
            entry.weapon     = player.weapon;
            entry.ability    = abilityName(player.ability);
            entry.boss       = bossName;
            entry.difficulty = difficultyName(difficulty);

            recordHighScore(entry);
        }
        else
        {
            cout << "\nYou lost!\nGame Over!\n\n";

            // Losses don't score, but seeing the board keeps the
            // "one more run" fire lit.
            showHighScores(difficulty);
        }

        playing = (promptNumber("Play again? (1 = yes / 2 = no)\n", 1, 2) == 1);
        clearScreen();
    }

    cout << "\nThanks for playing, come again!!!\n\n";
    waitForKey();
    return 0;
}

void intro(const std::string& heroName)
{
    // printSlow reveals the story line by line - a welcome should
    // feel like a welcome, not a wall of text.
    printSlow("\nI welcome you, brave guardian " + heroName
        + ", to the Holy Combat!!!\n\n"
          "Your objective will be to defeat a wave of enemies that are after the Holy Pen.\n"
          "Your trial will be over when you defeat their boss.\n");

    waitForKey();

    printSlow("\nYour stats are randomly assigned - but your weapon,\n"
              "and the ability it carries, are yours to choose.\n\n"
              "Spd decides how often you act: everyone's turn gauge fills\n"
              "by their Spd, and whoever fills it first moves. Fast enemies\n"
              "can act twice in a row - watch the turn order!\n");
}

void grantExp(Combatant& player, int amount)
{
    if (amount <= 0)
        return;

    player.exp += amount;
    cout << "\nYou gained " << amount << " exp!\n";

    // while (not if): big exp gains can grant more than one level.
    // Each level costs more than the last (see Config::expNeeded), so
    // the cost is re-checked against the player's CURRENT level.
    while (player.exp >= Config::expNeeded(player.level))
    {
        player.exp -= Config::expNeeded(player.level);
        levelUp(player);
    }
}

void levelUp(Combatant& player)
{
    // Remember the old numbers before rolling the gains, so the new
    // ones can be shown side by side with what they were.
    Combatant old = player;

    int hpGain = randRange(5, 15);

    player.level   += 1;
    player.hp      += hpGain;
    player.maxHp   += hpGain;

    // Combat stats grow gently (was 5-15 per level!). The old curve
    // made the final boss a pushover: 3-5 level-ups pushed the
    // player's defense past the boss's attack entirely. Hp keeps its
    // big roll above so leveling still feels good.
    player.atk     += randRange(2, 5);
    player.mAtk    += randRange(2, 5);
    player.defense += randRange(2, 5);
    player.mDef    += randRange(2, 5);

    // Speed grows slower than the other stats on purpose: with the
    // turn gauge, even +1 Spd means acting noticeably more often.
    player.speed   += randRange(1, 3);

    // ONE combined block instead of separate old/new screens:
    // the new value, with the old one next to it in parentheses.
    cout << "\nLevel Up! You are now level " << player.level << "!\n"
         << "(previous stats in parentheses)\n\n"
         << "Hp:   " << player.hp << " / " << player.maxHp
                     << "  (" << old.hp << " / " << old.maxHp << ")\n"
         << "Atk:  " << player.atk     << "  (" << old.atk     << ")\n"
         << "mAtk: " << player.mAtk    << "  (" << old.mAtk    << ")\n"
         << "Def:  " << player.defense << "  (" << old.defense << ")\n"
         << "mDef: " << player.mDef    << "  (" << old.mDef    << ")\n"
         << "Spd:  " << player.speed   << "  (" << old.speed   << ")\n\n";
    waitForKey();
}
