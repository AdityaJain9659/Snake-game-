# Quick Setup Guide for SFML

## Option 1: Direct Download (Recommended)

1. **Visit the official SFML download page:**
   https://www.sfml-dev.org/download.php

2. **Download the appropriate version:**
   - For your MinGW GCC 6.3.0: Look for "SFML 2.5.1" → "MinGW (GCC)" version
   - If GCC 6.3.0 specific version isn't available, download the closest compatible version
   - **Note:** SFML 2.5.x is compatible with GCC 4.7+, so any MinGW version should work

3. **Extract SFML:**
   - Extract the downloaded ZIP file
   - Place the extracted folder in your project directory or `C:\SFML-2.5.1`
   - The structure should be:
     ```
     SFML-2.5.1\
     ├── include\
     ├── lib\
     └── bin\
     ```

4. **Build the game:**
   ```bash
   build.bat C:\SFML-2.5.1
   ```
   Or if you extracted to project folder:
   ```bash
   build.bat .\SFML-2.5.1
   ```

## Option 2: Use Any Compatible SFML Version

SFML 2.5.1 works with GCC 4.7+, so if you have a different MinGW version, you can:

1. Download any SFML 2.5.x for MinGW
2. Use the build script with the correct path

## Option 3: Alternative Download Locations

- **GitHub Releases:** https://github.com/SFML/SFML/releases
- **Official Website:** https://www.sfml-dev.org/download.php

## After Download

Once SFML is downloaded and extracted:

```bash
# Use the build script
.\build.bat [path-to-sfml]

# Or build manually
g++ -std=c++11 ^
    -I"[SFML_PATH]\include" ^
    Entity.cpp Snake.cpp Food.cpp Board.cpp Game.cpp main.cpp ^
    -L"[SFML_PATH]\lib" ^
    -lsfml-graphics -lsfml-window -lsfml-system ^
    -o SnakeGame.exe

# Copy DLLs
copy "[SFML_PATH]\bin\*.dll" .
```

## Troubleshooting

**If build fails with "undefined reference":**
- Make sure you're using the correct library files (`.a` files for static linking, or `.dll` for dynamic)
- Check that the library path is correct

**If DLL errors occur when running:**
- Copy all DLLs from `SFML\bin\` to the same folder as `SnakeGame.exe`

