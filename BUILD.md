# Quick Build Guide

## Prerequisites

1. **SFML 2.5+** installed on your system
2. **CMake 3.15+** (recommended) OR a C++ compiler with SFML libraries

## Quick Start (CMake)

```bash
# 1. Clone or navigate to project directory
cd Snake-game-

# 2. Create build directory
mkdir build && cd build

# 3. Configure (replace path with your SFML installation)
cmake .. -DCMAKE_PREFIX_PATH="C:/SFML-2.5.1"

# 4. Build
cmake --build .

# 5. Copy SFML DLLs (Windows only)
# Copy sfml-graphics.dll, sfml-window.dll, sfml-system.dll 
# from SFML/bin to the build directory

# 6. Run
./SnakeGame  # or SnakeGame.exe on Windows
```

## Manual Build (MinGW)

```bash
g++ -std=c++11 -I"C:/SFML-2.5.1/include" \
    Entity.cpp Snake.cpp Food.cpp Board.cpp Game.cpp main.cpp \
    -L"C:/SFML-2.5.1/lib" \
    -lsfml-graphics -lsfml-window -lsfml-system \
    -o SnakeGame.exe
```

## Manual Build (MSVC)

```bash
cl /EHsc /std:c++11 ^
   /I"C:\SFML-2.5.1\include" ^
   Entity.cpp Snake.cpp Food.cpp Board.cpp Game.cpp main.cpp ^
   /link /LIBPATH:"C:\SFML-2.5.1\lib" ^
   sfml-graphics.lib sfml-window.lib sfml-system.lib ^
   /OUT:SnakeGame.exe
```

## Common Issues

**Problem**: CMake can't find SFML
- **Solution**: Use `-DCMAKE_PREFIX_PATH="path/to/SFML"`

**Problem**: Missing DLL errors
- **Solution**: Copy SFML DLLs from `SFML/bin/` to executable directory

**Problem**: Linker errors
- **Solution**: Verify SFML library path and ensure library files match your compiler

