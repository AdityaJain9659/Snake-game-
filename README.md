# C++ Snake Game - SFML GUI Version

A graphical Snake Game implemented in C++ using SFML (Simple and Fast Multimedia Library) that demonstrates Object-Oriented Programming (OOP) principles. The game runs in a standalone window with smooth graphics rendering.

## Features

- **Graphical Interface**: Uses SFML for rendering in a separate window
- **Smooth Gameplay**: Snake moves smoothly with visual feedback
- **OOP Design**: Demonstrates Encapsulation, Inheritance, and Polymorphism
- **Score Tracking**: Visual score display with game over screen
- **Restart Functionality**: Press R to restart after game over
- **Multiple Control Schemes**: Arrow keys or WASD for movement

## Project Structure

```
Snake-game-/
├── Entity.h/cpp          # Base class (demonstrates Inheritance)
├── Snake.h/cpp           # Derived class (inherits from Entity)
├── Food.h/cpp            # Derived class (inherits from Entity)
├── Board.h/cpp           # Board rendering class (SFML)
├── Game.h/cpp            # Main game controller (SFML window)
├── main.cpp              # Program entry point
├── CMakeLists.txt        # CMake build configuration
└── README.md             # This file
```

## Prerequisites

### Windows (MinGW or MSVC)

1. **Install CMake**: Download from [cmake.org](https://cmake.org/download/)
2. **Install SFML**: 
   - **Option A (Recommended)**: Download precompiled binaries from [SFML website](https://www.sfml-dev.org/download.php)
     - For MinGW: Download SFML 2.5.x for MinGW
     - For MSVC: Download SFML 2.5.x for Visual C++
   - **Option B**: Use vcpkg: `vcpkg install sfml`

3. **Compiler**:
   - **MinGW**: Install MinGW-w64
   - **MSVC**: Visual Studio 2019 or later (with C++ tools)

## Building the Project

### Method 1: Using CMake (Recommended)

#### Windows (MinGW)

```bash
# Create build directory
mkdir build
cd build

# Configure with CMake (replace path with your SFML installation)
cmake .. -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/path/to/SFML"

# Build
mingw32-make

# Run
./SnakeGame.exe
```

#### Windows (MSVC)

```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake .. -G "Visual Studio 16 2019" -DCMAKE_PREFIX_PATH="C:/path/to/SFML"

# Build (or open SnakeGame.sln in Visual Studio)
cmake --build . --config Release

# Run
./Release/SnakeGame.exe
```

### Method 2: Manual Compilation (MinGW)

If CMake doesn't work, you can compile manually:

```bash
# Set SFML paths (adjust according to your installation)
set SFML_DIR=C:/path/to/SFML
set INCLUDE=%SFML_DIR%/include
set LIB=%SFML_DIR%/lib

# Compile
g++ -std=c++11 ^
    -I"%INCLUDE%" ^
    Entity.cpp Snake.cpp Food.cpp Board.cpp Game.cpp main.cpp ^
    -L"%LIB%" -lsfml-graphics -lsfml-window -lsfml-system ^
    -o SnakeGame.exe

# Copy SFML DLLs to executable directory
copy "%SFML_DIR%\bin\*.dll" .
```

### Method 3: Using vcpkg (Easiest for Visual Studio)

```bash
# Install SFML via vcpkg
vcpkg install sfml:x64-windows

# Configure CMake with vcpkg toolchain
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake

# Build
cmake --build . --config Release
```

## Running the Game

1. **Build the project** using one of the methods above
2. **Ensure SFML DLLs are available**:
   - For MinGW: Copy `sfml-graphics.dll`, `sfml-window.dll`, `sfml-system.dll` from SFML/bin to your executable directory
   - For MSVC: Same as above, but use Release versions
3. **Run the executable**: `SnakeGame.exe` (or `SnakeGame` on Linux/Mac)

## Game Controls

- **Arrow Keys** or **W/A/S/D**: Move snake (Up/Down/Left/Right)
- **Q** or **Escape**: Quit game
- **R**: Restart game (when game over)

## SFML Installation Details

### Finding SFML Path for CMake

If CMake can't find SFML automatically, you need to set the `CMAKE_PREFIX_PATH`:

```bash
# Example paths (adjust to your installation)
MinGW: -DCMAKE_PREFIX_PATH="C:/SFML-2.5.1"
MSVC:  -DCMAKE_PREFIX_PATH="C:/SFML-2.5.1"
```

### SFML Directory Structure

SFML should have this structure:
```
SFML/
├── include/
│   └── SFML/
├── lib/
│   ├── libsfml-graphics.a (MinGW) or sfml-graphics.lib (MSVC)
│   ├── libsfml-window.a    (MinGW) or sfml-window.lib (MSVC)
│   └── libsfml-system.a   (MinGW) or sfml-system.lib (MSVC)
└── bin/
    ├── sfml-graphics.dll
    ├── sfml-window.dll
    └── sfml-system.dll
```

## Troubleshooting

### CMake can't find SFML

**Solution**: Manually specify the SFML path:
```bash
cmake .. -DCMAKE_PREFIX_PATH="C:/path/to/SFML"
```

### DLL errors when running

**Solution**: Copy SFML DLLs to the same directory as your executable:
```bash
copy C:\path\to\SFML\bin\*.dll .\build\
```

### Linking errors

**Solution**: Ensure you're using the correct library files:
- MinGW: Use `.a` files (static) or `.dll` files (dynamic)
- MSVC: Use `.lib` files matching your build configuration (Debug/Release)

### Compiler version issues

**Solution**: Ensure your compiler supports C++11. SFML 2.5 requires C++11 minimum.

## OOP Concepts Implementation

This project demonstrates:

1. **Encapsulation**: All classes hide internal data and provide controlled access
2. **Inheritance**: `Snake` and `Food` inherit from `Entity` base class
3. **Polymorphism**: Virtual methods (`update()`, `draw()`) overridden in derived classes

See inline comments in the source code for specific examples of each OOP principle.

## Project Dependencies

- **SFML 2.5+**: Graphics, window, and input handling
- **CMake 3.15+**: Build system (optional but recommended)
- **C++11 compatible compiler**: GCC 4.8+, Clang 3.3+, MSVC 2013+

## License

This project is for educational purposes, demonstrating OOP principles in C++.

---

**Note**: The game window title is set to "Snake Game - OOP Project" as specified. Enjoy playing!
