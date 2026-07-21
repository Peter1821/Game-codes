Hello, my name is Peter A. Figueroa González
I am a videogame programmer with experience in Unreal, Unity and C++
In here I will put code of my games.

# Holy Combat

Go to my releases to download and play the game.

A turn-based RPG battler written in modern C++ (C++20). Choose a weapon and one
of its abilities, then fight through escalating enemy formations to reach a final
boss — one of two, with a rare secret boss. Combat runs on a tick-based "active
time" turn system where every combatant's speed determines how often they act,
with a live turn-order preview so you can plan around it.

## Features

- **Tick-based (ATB) turn order** — speed decides how often each fighter acts,
  shown as a live turn-order preview every turn.
- **21 distinct weapon abilities** — crits, armor shred, life-steal, area
  cleaves, damage-over-time burn, stuns, and more.
- **Multi-enemy encounters** — face packs of enemies with single- and
  multi-target (AoE) tactics and focus-fire decisions.
- **Three difficulty tiers** — Squire, Guardian, and Nightmare, with smarter
  enemy AI on higher settings.
- **Multi-phase bosses** — including a boss that gains power from its bodyguard
  and a secret boss that rewrites its abilities each health bar.
- **Persistent high scores** — a separate leaderboard per difficulty, saved to
  disk between sessions.

## How to Play

*Holy Combat* is a console game. All you do is type a number and press **Enter**
to make choices — pick your weapon, choose your actions in battle, and fight
your way to the boss.

## Project Structure

Built around a single data-driven `Combatant` type and one unified battle loop
that handles the player, regular enemies, and multi-phase bosses alike. Enemies,
abilities, and encounters are defined as data, so new content is added without
touching combat logic. The code is separated into focused modules:

| File | Responsibility |
| --- | --- |
| `main.cpp` | Game loop, run flow, level-ups |
| `combat.cpp` / `combat.h` | The battle engine and turn system |
| `combatant.h` | The one `Combatant` type used by everyone |
| `factories.cpp` / `factories.h` | Builds the player, enemies, and encounters |
| `abilities.cpp` / `abilities.h` | Weapon abilities and their effects |
| `difficulty.h` | Difficulty tiers |
| `score.cpp` / `score.h` | High-score save/load and leaderboards |
| `ui.cpp` / `ui.h` | Console input, output, and pacing |
| `rng.h` | Random number helpers |
| `config.h` | All balance and tuning values in one place |

See `ROADMAP.md` for planned features and completed work.
