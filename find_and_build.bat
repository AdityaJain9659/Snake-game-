@echo off
echo.
echo ================================================
echo   Finding SFML and Building Snake Game
echo ================================================
echo.

REM Check common locations
set SFML_PATH=
if exist "C:\SFML-2.5.1\include\SFML\Graphics.hpp" set SFML_PATH=C:\SFML-2.5.1
if exist "C:\SFML\include\SFML\Graphics.hpp" set SFML_PATH=C:\SFML
if exist "SFML-2.5.1\include\SFML\Graphics.hpp" set SFML_PATH=SFML-2.5.1
if exist "SFML\include\SFML\Graphics.hpp" set SFML_PATH=SFML

if "%SFML_PATH%"=="" (
    echo SFML not found in common locations.
    echo.
    set /p SFML_PATH="Please enter the full path to SFML folder (e.g., C:\SFML-2.5.1): "
)

if not exist "%SFML_PATH%\include\SFML\Graphics.hpp" (
    echo.
    echo ERROR: SFML not found at: %SFML_PATH%
    echo Please check the path and try again.
    pause
    exit /b 1
)

echo.
echo Found SFML at: %SFML_PATH%
echo.
echo Building Snake Game...
echo.

call build.bat "%SFML_PATH%"

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ================================================
    echo   Build Complete! You can now run SnakeGame.exe
    echo ================================================
) else (
    echo.
    echo Build failed. Check the error messages above.
)

pause

