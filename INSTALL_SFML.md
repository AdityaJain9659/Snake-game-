# Installing SFML for Windows

The Snake Game GUI requires SFML 2.5 or later. Here are the installation options:

## Option 1: Quick Download (Recommended)

1. **Download SFML 2.5.1 for MinGW**:
   - Visit: https://www.sfml-dev.org/download.php
   - Download: **SFML 2.5.1 - MinGW (GCC 6.3.0) 64-bit** or **32-bit** (match your system)
   - Extract to `C:\SFML-2.5.1` (or any location you prefer)

2. **Structure should be**:
   ```
   C:\SFML-2.5.1\
   ├── include\
   │   └── SFML\
   ├── lib\
   └── bin\
   ```

## Option 2: Using vcpkg (Advanced)

```powershell
# Install vcpkg (if not already installed)
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat

# Install SFML
.\vcpkg install sfml:x64-windows
```

## Option 3: Direct Link

For MinGW GCC 6.3.0 64-bit:
https://github.com/SFML/SFML/releases/download/2.5.1/SFML-2.5.1-windows-gcc-6.3.0-mingw-64-bit.zip

For MinGW GCC 6.3.0 32-bit:
https://github.com/SFML/SFML/releases/download/2.5.1/SFML-2.5.1-windows-gcc-6.3.0-mingw-32-bit.zip

## After Installation

Once SFML is installed, you can compile with:

```bash
# Replace C:\SFML-2.5.1 with your actual SFML path
g++ -std=c++11 ^
    -IC:\SFML-2.5.1\include ^
    Entity.cpp Snake.cpp Food.cpp Board.cpp Game.cpp main.cpp ^
    -LC:\SFML-2.5.1\lib ^
    -lsfml-graphics -lsfml-window -lsfml-system ^
    -o SnakeGame.exe

# Copy DLLs
copy C:\SFML-2.5.1\bin\*.dll .
```

Or use CMake:
```bash
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH="C:\SFML-2.5.1"
cmake --build .
copy C:\SFML-2.5.1\bin\*.dll .
```

