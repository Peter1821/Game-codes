#pragma once
#include <random>

// Random int in [min, max], inclusive.
// Replaces every "rand() % N + offset" line with something readable:
//   randRange(30, 40)  instead of  rand() % 11 + 30
inline int randRange(int min, int max)
{
    // The engine is created and seeded exactly once, the first time
    // this function is called (that's what "static" does here).
    static std::mt19937 engine{ std::random_device{}() };

    std::uniform_int_distribution<int> dist(min, max);
    return dist(engine);
}

// True with the given percent chance. percentChance(25) = 25% true.
inline bool percentChance(int percent)
{
    return randRange(1, 100) <= percent;
}
