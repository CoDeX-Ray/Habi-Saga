# Habi Saga - Gamified Habit Formation System

**Habi Saga** is an immersive Console-Based Gamified Habit Formation System written entirely in C++. It relies on strong object-oriented design and abstraction to deliver an interactive UI featuring dynamic ASCII art directly within the Windows Command Prompt. By executing `compile.bat`, it uses standard `g++` to generate a lightweight, centered, and interactive console application.

## 🚀 Features

* **Abstract Architecture:** The `main.cpp` is clean and purely delegates control to the `Engine` core system, splitting the application domains into `/core`, `/models`, `/systems`, and `/ui`.
* **Centered Modern Console UI:** Uses Windows `<windows.h>` API to intercept the terminal window, forcing it to a default 120x30 geometric size and locking it to the literal center of your desktop screen.
* **Interactive ASCII Environments:** Input strings and commands directly *inside* visual boxes dynamically, without breaking the console line constraints natively experienced when using `std::cin`. 
* **Gamification Progress:** Track customized quests, earn XP, level up your Avatar up to Level 100, and Ascend to unlock Rebirth Badges! Visualize your progress bar, level bounds, and dynamic rank colors directly on the dashboard.
* **Searching & Sorting (DSA Focus):** Uses native algorithms (`MergeSort`, `QuickSort`, `BinarySearch`) to sort quests by date/reward bounds and explicitly search custom quests by keywords!
* **Local Security Storage:** Stores passwords and quest progresses locally using robust File I/O parsing, keeping user data partitioned.

## 📁 Directory Structure

```text
HabiSagaSystem/
├── build/                 # Compiled executable drops here
├── src/
│   ├── core/              # Game engine and Disk Storage sub-system
│   ├── models/            # Entity Data structures (User, Quest, Achievement)
│   ├── systems/           # Auth, Quests logic, Merge/Quick Sort Algorithms
│   ├── ui/                # ASCII renderers, Windows Window API scaling
│   └── main.cpp           # Program Entry Point
├── compile.bat            # Auto-build script
└── README.md
```

## 🛠️ Requirements & Installation

1. **OS:** Windows 10 / Windows 11 (Due to exclusive `<windows.h>` screen centering APIs).
2. **Compiler:** GNU GCC/G++ mapped to your PATH (e.g., MinGW).

**How to run:**
1. Open up a terminal in this directory.
2. Run `.\compile.bat` to build the required files.
3. Once successful, it will drop `HabiSaga.exe` into the `\build\` repository. Running it will instantly pop open the custom-sized ASCII GUI!

## ⚔️ How to Play

Upon startup, you will be met with the Habi Saga graphical splash screen.
1. Use `L` to Login or `R` to Register a new local account.
2. Ensure you try interacting with the **"Active Quests"** menu via the dashboard to type in the completion commands.
3. Enjoy your journey to positive lifestyle habits!
