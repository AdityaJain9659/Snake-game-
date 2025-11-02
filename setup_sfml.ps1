# PowerShell script to download and set up SFML for Snake Game
# This script will download SFML 2.5.1 for MinGW and extract it

Write-Host "=== SFML Setup Script ===" -ForegroundColor Cyan
Write-Host ""

# Detect system architecture
$arch = (Get-CimInstance Win32_OperatingSystem).OSArchitecture
if ($arch -like "*64*") {
    $sfmlVersion = "SFML-2.5.1-windows-gcc-6.3.0-mingw-64-bit"
    Write-Host "Detected: 64-bit system" -ForegroundColor Green
} else {
    $sfmlVersion = "SFML-2.5.1-windows-gcc-6.3.0-mingw-32-bit"
    Write-Host "Detected: 32-bit system" -ForegroundColor Green
}

$sfmlUrl = "https://github.com/SFML/SFML/releases/download/2.5.1/$sfmlVersion.zip"
$sfmlDir = "$PSScriptRoot\SFML-2.5.1"
$zipFile = "$PSScriptRoot\$sfmlVersion.zip"

# Check if SFML is already installed
if (Test-Path "$sfmlDir\include\SFML\Graphics.hpp") {
    Write-Host "SFML already found at: $sfmlDir" -ForegroundColor Green
    Write-Host "Skipping download..."
    $skipDownload = $true
} else {
    $skipDownload = $false
    
    Write-Host "Downloading SFML 2.5.1..." -ForegroundColor Yellow
    Write-Host "URL: $sfmlUrl" -ForegroundColor Gray
    Write-Host ""
    
    try {
        # Download SFML
        Invoke-WebRequest -Uri $sfmlUrl -OutFile $zipFile -UseBasicParsing
        Write-Host "Download complete!" -ForegroundColor Green
        
        Write-Host ""
        Write-Host "Extracting SFML..." -ForegroundColor Yellow
        
        # Extract to current directory
        Expand-Archive -Path $zipFile -DestinationPath $PSScriptRoot -Force
        
        # Rename extracted folder if needed
        $extractedFolder = "$PSScriptRoot\$sfmlVersion"
        if (Test-Path $extractedFolder) {
            if (Test-Path $sfmlDir) {
                Remove-Item $sfmlDir -Recurse -Force
            }
            Rename-Item -Path $extractedFolder -NewName "SFML-2.5.1"
        }
        
        Write-Host "Extraction complete!" -ForegroundColor Green
        
        # Clean up zip file
        if (Test-Path $zipFile) {
            Remove-Item $zipFile -Force
            Write-Host "Cleaned up download file." -ForegroundColor Gray
        }
        
    } catch {
        Write-Host ""
        Write-Host "ERROR: Failed to download SFML automatically." -ForegroundColor Red
        Write-Host "Error: $_" -ForegroundColor Red
        Write-Host ""
        Write-Host "Please download manually:" -ForegroundColor Yellow
        Write-Host "1. Visit: https://www.sfml-dev.org/download.php" -ForegroundColor Cyan
        Write-Host "2. Download SFML 2.5.1 for MinGW (GCC 6.3.0)" -ForegroundColor Cyan
        Write-Host "3. Extract to: $sfmlDir" -ForegroundColor Cyan
        exit 1
    }
}

Write-Host ""
Write-Host "=== SFML Setup Complete ===" -ForegroundColor Green
Write-Host ""
Write-Host "SFML Location: $sfmlDir" -ForegroundColor Cyan

# Verify installation
if (Test-Path "$sfmlDir\include\SFML\Graphics.hpp") {
    Write-Host "✓ SFML installation verified!" -ForegroundColor Green
    Write-Host ""
    Write-Host "You can now build the game using:" -ForegroundColor Yellow
    Write-Host "  build.bat $sfmlDir" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "Or manually:" -ForegroundColor Yellow
    Write-Host "  g++ -std=c++11 -I`"$sfmlDir\include`" Entity.cpp Snake.cpp Food.cpp Board.cpp Game.cpp main.cpp -L`"$sfmlDir\lib`" -lsfml-graphics -lsfml-window -lsfml-system -o SnakeGame.exe" -ForegroundColor Gray
    Write-Host "  copy `"$sfmlDir\bin\*.dll`" ." -ForegroundColor Gray
} else {
    Write-Host "✗ SFML installation verification failed!" -ForegroundColor Red
    Write-Host "Please check the installation manually." -ForegroundColor Yellow
    exit 1
}

