@echo off
REM Quick script to build and run Snake Game

set SFML_PATH=C:\Users\adity\Downloads\SFML-2.5.1-windows-gcc-7.3.0-mingw-64-bit\SFML-2.5.1

echo Checking for existing build...
if exist SnakeGame.exe (
    echo SnakeGame.exe found!
    echo.
    echo Copying DLLs if needed...
    copy "%SFML_PATH%\bin\sfml-*.dll" . >nul 2>&1
    copy "%SFML_PATH%\bin\openal32.dll" . >nul 2>&1
    echo.
    echo ========================================
    echo  Launching Snake Game!
    echo ========================================
    echo.
    SnakeGame.exe
    goto :end
)

echo.
echo ========================================
echo  Snake Game Not Built Yet
echo ========================================
echo.
echo The game needs to be compiled first.
echo.
echo To build, you need:
echo 1. Extract winlibs .7z file (GCC 15.2.0)
echo 2. Run: setup_new_gcc.bat
echo.
echo OR extract to: C:\Users\adity\Downloads\mingw64
echo Then this script will use it automatically.
echo.
pause

:end

