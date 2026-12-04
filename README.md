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

On startup, enter 2-6 players and choose whether to include AI opponents. Player 1
is human; when AI is enabled, the remaining players are controlled by the
integrated AI. During a human turn, the game displays the available keys:
choose a numbered card, press `T` to take a card, or `Q` to quit. After playing
a queen, choose a color with `H` (red hearts), `A` (green acorns), `L` (blue
leaves), or `B` (yellow bells). Cards use these colored letter labels instead
of suit symbols, so they remain distinguishable in Windows consoles without
Unicode suit-glyph support.

With code by Tech-Mouse. Additional code by Visual Studio Code and ist Copilot. They are very cool. Thanks to JC and them.

### How to play ###

Use the .exe to play. You should open the game in a terminal to see who wins.

Have fun
