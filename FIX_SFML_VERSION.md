# Issue: Wrong SFML Version

## Problem
You downloaded the **VC15 (Visual C++ 2017)** version of SFML, but you're using **MinGW GCC** compiler. These are incompatible!

## Solution: Download MinGW Version

You need to download the **MinGW version** of SFML instead.

### Quick Download Links:

1. **For 64-bit MinGW:**
   - Visit: https://www.sfml-dev.org/download.php
   - Look for "SFML 2.5.1" → **"MinGW (GCC 7.3.0 MinGW (SEH) - 64-bit"**
   - This will work with your GCC 6.3.0 (backward compatible)

2. **For 32-bit MinGW:**
   - Download "MinGW (GCC 7.3.0 MinGW (SEH) - 32-bit"

3. **Alternative - Direct from GitHub:**
   - https://github.com/SFML/SFML/releases/tag/2.5.1
   - Look for files containing "mingw" in the name

### After Downloading Correct Version:

1. Extract the new SFML folder
2. Use that path to build:
   ```
   .\build.bat [path-to-mingw-sfml]
   ```

### How to Tell Which Version You Have:

- **VC15 version**: Has `.lib` files in the `lib` folder (won't work with MinGW)
- **MinGW version**: Has `.a` files in the `lib` folder (will work with MinGW)

The VC15 version you have is for Visual Studio compilers, not MinGW.

