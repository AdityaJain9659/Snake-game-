@echo off
REM Script to add new GCC to PATH and build Snake Game

REM Try multiple possible paths
set MINGW_PATH1=C:\Users\adity\Downloads\winlibs-x86_64-posix-seh-gcc-15.2.0-mingw-w64ucrt-13.0.0-r3\mingw64\bin
set MINGW_PATH2=C:\Users\adity\Downloads\mingw64\bin
set SFML_PATH=C:\Users\adity\Downloads\SFML-2.5.1-windows-gcc-7.3.0-mingw-64-bit\SFML-2.5.1

echo ========================================
echo  Setting up GCC and Building
echo ========================================
echo.

REM Check which GCC path exists
set MINGW_PATH=
if exist "%MINGW_PATH1%\g++.exe" (
    set MINGW_PATH=%MINGW_PATH1%
    echo Found GCC at: %MINGW_PATH1%
) else if exist "%MINGW_PATH2%\g++.exe" (
    set MINGW_PATH=%MINGW_PATH2%
    echo Found GCC at: %MINGW_PATH2%
) else (
    echo ERROR: GCC not found in either location!
    echo.
    echo Tried:
    echo   %MINGW_PATH1%
    echo   %MINGW_PATH2%
    echo.
    echo Please extract the winlibs .7z file first!
    echo You can use 7-Zip: https://www.7-zip.org/
    pause
    exit /b 1
)

echo Found GCC at: %MINGW_PATH%
echo.

REM Add to PATH for this session
set PATH=%MINGW_PATH%;%PATH%

REM Verify GCC version
echo Checking GCC version:
"%MINGW_PATH%\g++" --version
echo.

REM Build the game
echo ========================================
echo  Building Snake Game...
echo ========================================
echo.

"%MINGW_PATH%\g++" -std=c++11 -I"%SFML_PATH%\include" Entity.cpp Snake.cpp Food.cpp Board.cpp Game.cpp main.cpp -L"%SFML_PATH%\lib" -lsfml-graphics -lsfml-window -lsfml-system -o SnakeGame.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo  BUILD SUCCESSFUL!
    echo ========================================
    echo.
    echo Copying DLLs...
    copy "%SFML_PATH%\bin\sfml-*.dll" .
    copy "%SFML_PATH%\bin\openal32.dll" .
    echo.
    echo ========================================
    echo  Ready to Play!
    echo ========================================
    echo.
    echo Run: SnakeGame.exe
    echo.
) else (
    echo.
    echo Build failed. Check errors above.
    pause
)

