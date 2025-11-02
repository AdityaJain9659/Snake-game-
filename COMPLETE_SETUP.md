# Complete Setup Guide

## Current Situation

You have:
- ✅ MinGW GCC compiler (or winlibs package)
- ❌ SFML VC15 version (won't work with MinGW)
- ❌ Need SFML MinGW version

## What You Need to Do

### Step 1: Extract MinGW Compiler (if needed)

If your winlibs package (`winlibs-x86_64-posix-seh-gcc-14.2.0-mingw-w64ucrt-12.0.0-r2.7z`) is not yet extracted:

1. Extract the `.7z` file (you'll need 7-Zip: https://www.7-zip.org/)
2. Extract to: `C:\mingw64` (or any location)
3. Add `C:\mingw64\bin` to your PATH environment variable
4. Verify: Run `g++ --version` in terminal

### Step 2: Download SFML MinGW Version

**You MUST download the MinGW version, not VC15!**

1. Go to: https://www.sfml-dev.org/download.php
2. Scroll to "SFML 2.5.1" section
3. Download: **"MinGW (GCC 7.3.0 MinGW (SEH) - 64-bit"** (or 32-bit if you need 32-bit)
   - This works with GCC 6.3.0 and newer versions
4. Extract the ZIP file
5. Remember the extraction path (e.g., `C:\Users\adity\Downloads\SFML-2.5.1-MinGW`)

### Step 3: Build the Game

Once you have the MinGW SFML version extracted, provide me the path and I'll build it!

**Example paths:**
- `C:\Users\adity\Downloads\SFML-2.5.1-MinGW`
- `C:\SFML-2.5.1`
- Any folder where you extracted the MinGW SFML

## Quick Reference

**To identify MinGW SFML:**
- ✅ Has `.a` files in `lib` folder (like `libsfml-graphics.a`)
- ❌ Has `.lib` files (VC15 version, won't work)

**Current SFML versions you have:**
- `C:\Users\adity\Downloads\SFML-2.5.1` → VC15 (❌ not compatible)
- `C:\Users\adity\Downloads\SFML-2.5.1-windows-vc15-64-bit` → VC15 (❌ not compatible)

## Next Steps

1. Download SFML MinGW version
2. Extract it
3. Tell me the path
4. I'll build the game for you!

