#include "ui.h"
#include "abilities.h"
#include "combatant.h"
#include "config.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>

#ifdef _WIN32
#include <io.h>       // _isatty / _fileno
#else
#include <unistd.h>   // isatty / fileno
#endif

using std::cin;
using std::cout;

namespace
{
    // True when a real person is watching the console. When output is
    // piped to a file (tests, logs), the pacing delays would just slow
    // things down for nobody - so they turn themselves off.
    bool isConsole()
    {
#ifdef _WIN32
        return _isatty(_fileno(stdout)) != 0;
#else
        return isatty(fileno(stdout)) != 0;
#endif
    }
}

void beat()
{
    if (isConsole())
        std::this_thread::sleep_for(std::chrono::milliseconds(Config::BEAT_MS));
}

void printSlow(const std::string& text)
{
    // Print line by line, flushing each one so it actually appears
    // before the delay (cout normally holds text back in a buffer).
    size_t start = 0;
    while (start <= text.size())
    {
        size_t end = text.find('\n', start);
        if (end == std::string::npos)
            end = text.size();

        cout << text.substr(start, end - start) << "\n" << std::flush;

        if (isConsole())
            std::this_thread::sleep_for(std::chrono::milliseconds(Config::LINE_MS));

        start = end + 1;
    }
}

void waitForKey()
{
    cout << "Press Enter to continue...";
    std::string dummy;
    std::getline(cin, dummy);
}

void clearScreen()
{
#ifdef _WIN32
    std::system("cls");
#else
    // ANSI escape codes: clear screen + move cursor to top-left.
    cout << "\033[2J\033[H";
#endif
}

void printStats(const Combatant& c)
{
    cout << c.name << "\n";

    if (c.level > 0)
        cout << "Level: " << c.level << "\n";

    cout << "\nHp: " << c.hp << " / " << c.maxHp << "\n";

    if (c.maxMp > 0)
        cout << "Mp: " << c.mp << " / " << c.maxMp << "\n";

    cout << "Atk: "  << c.atk     << "\n"
         << "mAtk: " << c.mAtk    << "\n"
         << "Def: "  << c.defense << "\n"
         << "mDef: " << c.mDef    << "\n"
         << "Spd: "  << c.speed   << "\n";

    if (c.expReward > 0)
        cout << "Exp reward: " << c.expReward << "\n";

    if (c.healthBars > 1)
        cout << "Health bars: " << c.healthBars << "\n";

    cout << "Weapon: " << c.weapon << "\n";

    // Show what the weapon does - for enemies this doubles as a
    // warning about what you're up against.
    if (c.ability != Ability::None)
        cout << "Ability: " << abilityName(c.ability)
             << " - " << abilityDescription(c.ability) << "\n";

    cout << "\n";
}

int promptNumber(const std::string& prompt, int min, int max)
{
    while (true)
    {
        cout << prompt;

        std::string input;
        std::getline(cin, input);

        try
        {
            size_t charsUsed = 0;
            int value = std::stoi(input, &charsUsed);

            // charsUsed == input.size() rejects things like "2abc".
            if (charsUsed == input.size() && value >= min && value <= max)
                return value;
        }
        catch (...)
        {
            // Not a number at all - fall through to the retry message.
        }

        cout << "\nPlease enter a number between " << min
             << " and " << max << ".\n\n";
    }
}

std::string promptLine(const std::string& prompt, const std::string& defaultValue)
{
    cout << prompt;

    std::string input;
    std::getline(cin, input);

    return input.empty() ? defaultValue : input;
}
