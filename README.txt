Tools Used:
1- A C++17 compiler (GCC 7+)
2- GNU Make
3- Qt 6 with the Widgets module

Tested with: MSYS2 (x86_64_20260927), GNU Make 4.4.1, Qt 6.12.0 and Qt Creator 20.0.2.

---

Project Structure

The project is structured as follows:
.
├── include/
│   ├── BoardGame_Frameword.h
│   ├── diamondXO.h
│   ├── Four-in-a-row.h
│   ├── inf-XO.h
|   ├── memory_xo.h
|   ├── misere.h
|   ├── numerical_tic_tac_toe.h
|   ├── obstacle_xo.h
|   ├── pyramid.h
|   ├── SU_Game.h
|   ├── word_tic_tac_toe.h
|   ├── XO4.h
│   └── XO5.h
│
├── src/
│   ├── main.cpp
│   ├── diamondXO.cpp
│   ├── Four-in-a-row.cpp
│   ├── inf-XO.cpp
|   ├── memory_xo.cpp
|   ├── misere.cpp
|   ├── numerical_tic_tac_toe.cpp
|   ├── obstacle_xo.cpp
|   ├── pyramid.cpp
|   ├── SU_Game.cpp
|   ├── word_tic_tac_toe.cpp
|   ├── XO4.cpp
│   └── XO5.cpp
|
├── gui/
|   ├── main.cpp
│   ├── mainwindow.cpp
│   ├── mainwindow.h
│   ├── mainwindow.ui
│   └── gui.pro
│
├── README.txt
├── dic.txt
├── TEAM.txt
└── Makefile

---

Setup and Build:

- On Windows:
    - CLI version:
        1. Install MSYS2 from https://www.msys2.org and open the **MSYS2 UCRT64** terminal.
        2. Install the compiler and make: `pacman -S mingw-w64-ucrt-x86_64-gcc make`
        3. Go to the project folder (`cd "/c/path/to/project"`) and run `make`.
        4. Run `./board_games.exe`.
    - GUI version:
        1. Install Qt Creator from the official Qt website. In the installer, select Qt 6 with a **MinGW 64-bit** kit.
        2. In Qt Creator, choose *File → Open File or Project* and open `gui/gui.pro`.
        3. Select the MinGW kit when asked, then press the **Run** button.
- On Linux:
    - CLI version:
        1. Install the tools (Ubuntu/Debian): `sudo apt install build-essential`
        2. From the project folder, run `make`, then `./board_games`.
    - GUI version:
        1. Install Qt (Ubuntu/Debian): `sudo apt install build-essential qt6-base-dev`
            (on other distros, install the equivalent Qt 6 development package)
        2. Go into the gui folder: `cd /path/to/project/`
        3. Run `qmake6 gui.pro`, then `make -j$(nproc)`.
        4. Run `./board_games_gui`.

        *Troubleshooting:* if the GUI crashes at startup with a GLib error mentioning "xsettings" and "antialiasing", run it with an empty Qt theme setting:

            QT_QPA_PLATFORMTHEME= ./board_games_gui

        (To avoid typing this every time, run `sudo apt remove qt6-gtk-platformtheme`.)
