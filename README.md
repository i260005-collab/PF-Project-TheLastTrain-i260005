
# The Last Train - Programming Fundamentals Project

**Course:** CS-1002: Programming Fundamentals  
**Program:** AI & DS

## 1. Project Overview

The Last Train is a text-based rescue simulation game developed in C++. The player explores a five-floor building, collects items, solves clues, rescues a passenger and a cat, and prepares the train before energy or time runs out.

## 2. Game Objectives

The player must collect the required keys and items, solve the cabinet code, activate Lift 2, rescue the passenger, secure the cat, and prepare the train in Floor 5, Room 2.

- **Victory:** Complete all mission objectives before energy or time reaches zero.
- **Failure:** Energy or time reaches zero before completing the mission.

## 3. Architecture Overview

This project follows procedural programming concepts.

- **No Structs / No OOP:** The project uses primitive data types (`int`, `char`, `bool`) and arrays rather than structures or classes.
- `include/`: Header files and shared definitions.
- `src/core/`: C++ source files containing the game implementation.
- `data/`: Building map, initial game state, and test input files.
- `out/`: Save files, action logs, and game summary reports.
- `docs/`: Project diagram, flowchart, and console screenshot.

## 4. Technologies Used

- C++
- C++17
- g++ Compiler
- Ubuntu Terminal
- Text Editor

## 5. Build Instructions

Compile the project:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```

Run the game:

```bash
./last_train
```

## 6. Game Commands

| Command | Description |
|---|---|
| `move <floor> <room>` | Move to a connected room |
| `inspect` | Inspect the current room |
| `collect <symbol>` | Collect an item |
| `use <symbol>` | Use an item |
| `unlock <code>` | Unlock the cabinet |
| `status` | Display player status |
| `map` | Display the building map |
| `goals` | Display mission objectives |
| `help` | Display available commands |
| `save` | Save game progress |
| `load` | Load saved progress |
| `quit` | Exit the game |

## 7. Testing

Test input files are available in the `data/` directory. They cover basic commands, invalid input, movement, inspection, item collection, and save/load operations.

Example:

```bash
./last_train < data/test-basic.txt
```

## 8. Output Files

The `out/` directory contains:

- `action_log.txt` – Records player commands and game status.
- `savegame.txt` – Stores saved game progress.
- `game_summary.txt` – Records the final result, score, resources, and objectives.

## 9. Documentation

The `docs/` directory contains:

- `Project_Diagram.jpg` – Project architecture diagram.
- `Flowchart.png` – Main game flowchart.
- `ConsoleUI.png` – Screenshot of the console interface.

## 10. Conclusion

The project demonstrates procedural programming, modular code organization, arrays, functions, conditional statements, loops, and file handling through a text-based simulation game.


## 11. Determinism Verification

Build the game using the build command above, then run the same test input twice:

```bash
./last_train < data/test-win.txt > out/run1.txt
cp out/game_summary.txt /tmp/summary1.txt
cp out/savegame.txt /tmp/savegame1.txt
cp out/action_log.txt /tmp/actionlog1.txt

./last_train < data/test-win.txt > out/run2.txt

diff out/run1.txt out/run2.txt
diff /tmp/summary1.txt out/game_summary.txt
diff /tmp/savegame1.txt out/savegame.txt
diff /tmp/actionlog1.txt out/action_log.txt
```

If every `diff` prints nothing, the outputs are identical, so the simulation is deterministic.
