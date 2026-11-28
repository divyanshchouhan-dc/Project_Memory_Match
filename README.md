[memory_match_github_readme.md](https://github.com/user-attachments/files/35554349/memory_match_github_readme.md)
## Overview

**Memory Match** brings the classic concentration card-flipping puzzle directly to the command-line terminal. Built using standard C libraries with zero external dependencies, the game shuffles hidden number pairs onto a 2D grid and challenges players to clear the board in as few moves as possible.

Every move features real-time **ANSI colour feedback**—highlighting matched pairs in vibrant green and temporary mismatches in red—paired with strict input validation so invalid keystrokes never crash or loop the game.

## Difficulty Modes & Rating System

Players choose from three grid sizes at the start of every match, with performance graded on a **1 to 3 star scale** upon completion:

| Difficulty | Grid Size | Total Cards | Number Pairs | Star Rating Goal |
| :--- | :--- | :--- | :--- | :--- |
| **Easy** | 2*2 | 4 | 2 Pairs | Fewest moves earns `3 Stars (Excellent!)` |
| **Medium** | 4*4 | 16 | 8 Pairs | Balanced memory challenge |
| **Hard** | 4*5 | 20 | 10 Pairs | Ultimate grid recall test |

## Key Features

* **True Fisher–Yates Grid Shuffle:** Flattens 2D coordinates (`row = i / cols`, `col = i % cols`) to guarantee an unbiased, uniform permutation on every run using `rand()` seeded with `time(NULL)`.
* **ANSI Colour-Coded Console UI:** Crisp cyan banners, gold coordinate headers, green matched pairs, and red mismatch alerts across Windows Terminal, PowerShell, Linux, and macOS.
* **Bulletproof Input Validation:** Custom `readInteger()` and `clearInputBuffer()` handlers safely reject letters, symbols, out-of-bounds coordinates, already-matched cards, and duplicate selections.
* **Modular 15-Function Architecture:** Clean separation of concerns across board setup, rendering, input parsing, game loop, and scoring.
* **Seamless Replay Loop:** Play consecutive rounds across different difficulties or return directly to the main menu.

## Game Logic & Execution Flow

```mermaid
flowchart TD
    A([Start Program]) --> B[Seed RNG & Show Main Menu]
    B --> C{Menu Choice}
    C -->|3. Exit| Z([Exit Game])
    C -->|2. How to Play| D[Display Rules & Return]
    D --> B
    C -->|1. Play Game| E[Select Difficulty: Easy / Medium / Hard]
    E --> F[Initialize Pairs & Run Fisher-Yates Shuffle]
    F --> G[Render Board with ANSI Colours]
    G --> H[Select & Validate Card 1 & Card 2]
    H --> I{Do Cards Match?}
    I -->|Yes| J[Mark Green & Increment Matched Pairs]
    I -->|No| K[Flash Red Mismatch & Flip Back]
    J --> L{All Pairs Found?}
    K --> G
    L -->|No| G
    L -->|Yes| M[Display Total Moves & 1-3 Star Rating]
    M --> N{Play Again?}
    N -->|Yes| E
    N -->|No| B
```

## C Concepts & Architecture

| C Concept | Implementation in Project |
| :--- | :--- |
| **2D Arrays** | `board[][]` stores hidden tile values while `state[][]` tracks card states (`HIDDEN`, `REVEALED`, `MATCHED`). |
| **Pointers (Pass-by-Reference)** | `chooseDifficulty(&rows, &cols)` and `selectCard()` mutate caller variables directly. |
| **User-Defined Functions** | Modular design split into 14 specialized helper functions plus `main()`. |
| **Nested Loops** | Used for pair generation, 2D Fisher–Yates shuffling, and formatted grid rendering. |
| **Control Flow (`switch` / `if-else`)** | Drives menu routing, difficulty dimensions, card validation rules, and star rating thresholds. |
| **Input Buffer Management** | `scanf()` return checks paired with `clearInputBuffer()` prevent infinite loops on non-numeric input. |

### Function Breakdown

* `main()` / `showMenu()` / `showInstructions()` — Entry point, RNG seeding, and menu navigation.
* `playGame()` / `chooseDifficulty()` — Round lifecycle and grid dimension setup (`2x2`, `4x4`, `4x5`).
* `setupBoard()` / `displayBoard()` — Pair population, Fisher–Yates shuffle, and ANSI terminal rendering.
* `runGame()` / `selectCard()` / `readInteger()` — Turn execution, coordinate validation, and safe input parsing.
* `showVictory()` / `askPlayAgain()` — Move tally, 1–3 star rating calculation, and replay prompt.

## Getting Started

### Prerequisites

* A standard C compiler such as **GCC** (MinGW on Windows, GCC on Linux, or Clang on macOS).
* Any terminal supporting ANSI escape codes (Windows Terminal, VS Code Terminal, Linux/macOS Terminal).

### Compile & Run

1. **Clone the repository:**

   ```bash
   git clone https://github.com/divyanshchouhan-dc/memory-match.git
   cd memory-match
   ```

2. **Compile with warnings enabled:**

   ```bash
   gcc -Wall main.c -o memory_match
   ```

3. **Run the game:**

   * **Linux / macOS:**

     ```bash
     ./memory_match
     ```

   * **Windows (PowerShell / CMD):**

     ```powershell
     .\memory_match.exe
     ```

## Repository Structure

```text
memory-match/
├── main.c                                            # Complete C source code
├── README.md                                         # Project documentation
├── FOCP_I_Project_Documentation_Memory_Match-v2.docx # Formal academic mini-project report
└── screenshots/                                      # Terminal output captures (Menu, Gameplay, Victory)
```

## Team — Chai and Code (Section G)

| S.No | Name | Roll Number | Role & Contribution |
| :--- | :--- | :--- | :--- |
| 1 | **Divyansh Chouhan** | `26CSU279` | **Team Leader & Lead Developer:** Architecture, game loop, integration |
| 2 | **Divyansh Bhatia** | `26CSU276` | **Board & Shuffle Developer:** 2D arrays, Fisher–Yates shuffle algorithm |
| 3 | **Navya Pandey** | `26CSU296` | **Input Validation Developer:** Safe integer parsing & coordinate checks |
| 4 | **Avishi Chaudhary** | `26CSU402` | **UI & Console Developer:** Menus, grid layout, ANSI colour styling |
| 5 | **Ayush** | `26CSU278` | **QA & Documentation:** Move scoring, star ratings, project report |
