# ZOOrk

A console text-adventure game written in C++20. The player explores an abandoned
school, collects items, talks to characters, unlocks doors and follows a chain of
puzzles to reach and defeat the creature in the basement.

The engine skeleton in this repository derives from coursework source files that
carry a "Created by Richard Skarbez" header (2023). The world, items, puzzles,
NPCs and gameplay logic are implemented in `GameLoader.cpp` and `ZOOrkEngine.cpp`.

## Key features

- Turn-based text adventure with a command prompt and free-text parser.
- World of 19 rooms connected by passages, including one-way routes and rooms
  that require a light source to enter.
- Items with a takeable flag, take guards, containers that hold other items, and
  equippable gear that grants status effects.
- Status effects: `FLYING`, `ILLUMINATING`, `FILTERED_AIR`.
- Locked doors that open with a required item (faculty keycard).
- Interactive devices that react to a specific item and change global game state
  (fusebox, microwave, server rack, synthesis bench, the creature).
- NPCs with keyword-based dialogue topics (`ask <npc> about <topic>`).
- Multi-step puzzle chain: restore power, thaw bait, gather reagents, craft a
  trap, then bait and ignite it.
- Win and loss states: dark rooms kill the player without light; the creature can
  be defeated only with the crafted trap and an ignition source.
- Room entry commands built on the command pattern, plus null-object variants
  for absent rooms and passages.

## Tech stack

- C++20
- Standard library only (no third-party dependencies)
- CMake 3.23+ (optional build path)
- `g++` with `build.bat` (Windows build script)
- Object-oriented design: command pattern, singleton (`Player`), null object
  (`NullRoom`, `NullPassage`, `NullCommand`), and inheritance from `GameObject`

## Project structure

```
PSD_ZOOrk-main/
├── CSE3PSD Programming Assignment 3a 2024.docx   # assignment brief
├── Zoork Story Concept.docx                      # story notes
├── Zoork UML (Part 1 Only).drawio.png            # design diagram
└── ZOOrk/
    ├── main.cpp                  # entry point: loads the game, starts the engine
    ├── build.bat                 # g++ build script producing zoork.exe
    ├── CMakeLists.txt            # CMake target ZOOrk
    ├── GameLoader.h/.cpp         # builds rooms, passages, items, NPCs, doors
    ├── ZOOrkEngine.h/.cpp        # command loop and command handlers
    ├── GameState.h               # shared puzzle/flag state
    ├── GameObject.h/.cpp         # base name/description type
    ├── Location / Room / Passage # world graph and entry behaviour
    ├── Door.h/.cpp               # lockable passage requiring an item
    ├── Character / Player / NPC  # actors, inventory, dialogue
    ├── Item / ContainerItem /
    │   EquippableItem /
    │   InteractiveDevice         # item types and interactions
    ├── Command.h, *Command.*     # command pattern implementations
    ├── StatusEffect.h            # flying, illuminating, filtered air
    └── cmake-build-debug/        # local CMake build output
```

## Installation and setup

Requirements: a C++20 compiler (`g++` for the batch script, or any compiler
supported by CMake) and, for the CMake path, CMake 3.23 or newer.

1. Copy or clone the repository.
2. Open a terminal in the `ZOOrk` source folder:

   ```
   cd PSD_ZOOrk-main/ZOOrk
   ```

3. Build with the Windows batch script:

   ```
   build.bat
   ```

   This runs `g++` over all `.cpp` files and writes `zoork.exe` in the same
   folder.

   Or build with CMake:

   ```
   cmake -S . -B build
   cmake --build build
   ```

4. Run the game:

   ```
   ./zoork.exe
   ```

   For the CMake build, run the `ZOOrk` executable from the build folder.

## Environment variables

None. The game reads no environment variables and uses no external services or
credentials.

## Usage and scripts

Start the game and type commands at the `>` prompt. Directions accept
`n`, `s`, `e`, `w`, `u`, `d` as shortcuts.

| Command | Action |
| --- | --- |
| `go <direction>` | Move north, south, east, west, up or down |
| `look` / `inspect` | Describe the current room |
| `look at <item>` | Examine an item in the room or inventory |
| `take <item>` / `get <item>` | Pick up an item |
| `drop <item>` | Drop an item in the current room |
| `search <container>` | Look inside a container |
| `examine <target>` | Inspect hidden areas or creatures |
| `ask <npc> about <topic>` | Talk to an NPC |
| `use <item> on <target>` | Use an item on an interactive device |
| `equip <item>` / `unequip <item>` | Wear or remove gear that grants a status effect |
| `help` | Show the in-game command menu |
| `quit` | Exit the game |

Available scripts:

- `build.bat` — compiles every source file listed in the script into
  `zoork.exe` with `g++`.
