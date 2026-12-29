# MauMau

## Build and run

Build the Windows executable with CMake and Visual Studio:

```powershell
cmake -S . -B build
cmake --build build --config Release
.\Mau-Mau.exe
```

The executable is written to the project root and statically links the MSVC
runtime, so it does not need the Visual C++ Redistributable installed. It still
requires Windows system libraries and a compatible Windows architecture. The
same CMake project can also be built on Linux with an available C++ compiler,
but that produces a Linux executable rather than a Windows `.exe`.

On startup, choose MauMau, UNO, or Skip-Bo; then choose 2-6 players and set
each seat to Human or AI. Human players share the keyboard and pass the game
between turns. Each game shows its available actions during play.

MauMau uses numbered card choices, `T` to draw, and `Q` to quit. After playing a
queen, choose `H` (red hearts), `A` (green acorns), `L` (blue leaves), or `B`
(yellow bells). Cards use colored letter labels instead of suit symbols, so
they remain distinguishable in Windows consoles without Unicode suit-glyph
support.

UNO matches colors or numbers and includes Skip, Reverse, Draw Two, Wild, and
Wild Draw Four cards. A Wild Draw Four can be challenged; draw cards do not
stack. UNO includes two copies of each colored number/action card, as in the
standard deck. Skip-Bo uses 1-12 building piles, wild Skip-Bo cards, four
discard piles per player, and personal stock piles. Empty your stock pile to
win.

With code by Tech-Mouse. Additional code by Visual Studio Code and ist Copilot. They are very cool. Thanks to JC and them.

### How to play ###

Use the .exe to play. You should open the game in a terminal to see who wins.

Have fun
