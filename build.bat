@echo off
REM Build script for Snake Game with SFML
REM Usage: build.bat [SFML_PATH]
REM Example: build.bat C:\SFML-2.5.1

setlocal

if "%1"=="" (
    echo.
    echo ERROR: SFML path not provided!
    echo.
    echo Usage: build.bat [SFML_PATH]
    echo Example: build.bat C:\SFML-2.5.1
    echo.
    echo Or set SFML_DIR environment variable:
    echo   set SFML_DIR=C:\SFML-2.5.1
    echo   build.bat
    echo.
    exit /b 1
)

set SFML_DIR=%1
set INCLUDE_PATH=%SFML_DIR%\include
set LIB_PATH=%SFML_DIR%\lib
set BIN_PATH=%SFML_DIR%\bin

if not exist "%INCLUDE_PATH%\SFML\Graphics.hpp" (
    echo ERROR: SFML not found at %SFML_DIR%
    echo Please check the path and try again.
    exit /b 1
)

echo.
echo Building Snake Game...
echo SFML Path: %SFML_DIR%
echo.

g++ -std=c++11 ^
    -I"%INCLUDE_PATH%" ^
    Entity.cpp Snake.cpp Food.cpp Board.cpp Game.cpp main.cpp ^
    -L"%LIB_PATH%" ^
    -lsfml-graphics -lsfml-window -lsfml-system ^
    -o SnakeGame.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful!
    echo.
    echo Copying SFML DLLs...
    copy "%BIN_PATH%\*.dll" . >nul 2>&1
    if %ERRORLEVEL% EQU 0 (
        echo DLLs copied successfully.
        echo.
        echo You can now run: SnakeGame.exe
    ) else (
        echo WARNING: Could not copy DLLs automatically.
        echo Please copy DLLs from %BIN_PATH% to this directory manually.
    )
) else (
    echo.
    echo Build failed! Check the error messages above.
)

endlocal

