@echo off
set SFML_PATH=C:\Users\adity\Downloads\SFML-2.5.1-windows-gcc-7.3.0-mingw-64-bit\SFML-2.5.1

echo Building Snake Game...
g++ -std=c++11 -I"%SFML_PATH%\include" Entity.cpp Snake.cpp Food.cpp Board.cpp Game.cpp main.cpp -L"%SFML_PATH%\lib" -lsfml-graphics -lsfml-window -lsfml-system -o SnakeGame.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful!
    echo Copying DLLs...
    copy "%SFML_PATH%\bin\sfml-*.dll" .
    copy "%SFML_PATH%\bin\openal32.dll" .
    echo.
    echo Ready to run! Execute: SnakeGame.exe
) else (
    echo Build failed!
    pause
)

