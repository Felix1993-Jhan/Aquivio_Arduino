@echo off
chcp 65001 >nul
cls
echo ========================================
echo Arduino Development Environment Setup
echo ========================================
echo.
echo This script will install:
echo   - Arduino CLI (36MB)
echo   - Arduino AVR Core
echo   - Required Libraries (TimerOne, DallasTemperature, OneWire)
echo   - PuTTY Serial Monitor (1.7MB)
echo.
echo Total download size: ~40MB
echo.
pause
echo.

REM Check if already installed
if exist arduino-cli.exe (
    echo Arduino CLI is already installed, skipping...
    goto :install_libs
)

echo ========================================
echo [1/4] Downloading Arduino CLI...
echo ========================================
echo.
powershell -Command "Invoke-WebRequest -Uri 'https://downloads.arduino.cc/arduino-cli/arduino-cli_latest_Windows_64bit.zip' -OutFile 'arduino-cli.zip'"

if not exist arduino-cli.zip (
    echo Download failed! Please check your internet connection.
    pause
    exit /b 1
)

echo Extracting...
powershell -Command "Expand-Archive -Path 'arduino-cli.zip' -DestinationPath '.' -Force"
del arduino-cli.zip

if not exist arduino-cli.exe (
    echo Extraction failed!
    pause
    exit /b 1
)

echo Arduino CLI installed successfully!
echo.

echo ========================================
echo [2/4] Initializing Arduino CLI...
echo ========================================
echo.

echo Initializing configuration...
arduino-cli.exe config init

echo Updating core index...
arduino-cli.exe core update-index

echo Installing Arduino AVR core...
arduino-cli.exe core install arduino:avr

echo.
echo Arduino CLI initialized successfully!
echo.

:install_libs
echo ========================================
echo [3/4] Installing Arduino Libraries...
echo ========================================
echo.

echo Installing TimerOne...
arduino-cli.exe lib install TimerOne

echo Installing DallasTemperature...
arduino-cli.exe lib install DallasTemperature

echo Installing OneWire...
arduino-cli.exe lib install OneWire

echo.
echo Libraries installed successfully!
echo.

REM Check if PuTTY already installed
if exist putty.exe (
    echo PuTTY is already installed, skipping...
    goto :verify
)

echo ========================================
echo [4/4] Downloading PuTTY...
echo ========================================
echo.

powershell -Command "Invoke-WebRequest -Uri 'https://the.earth.li/~sgtatham/putty/latest/w64/putty.exe' -OutFile 'putty.exe'"

if not exist putty.exe (
    echo PuTTY download failed! You can download it manually later.
    echo Continuing anyway...
) else (
    echo PuTTY installed successfully!
)
echo.

:verify
echo ========================================
echo Verifying Installation...
echo ========================================
echo.

echo Checking Arduino CLI...
arduino-cli.exe version

echo.
echo Checking installed cores...
arduino-cli.exe core list

echo.
echo Checking installed libraries...
arduino-cli.exe lib list

echo.

if exist putty.exe (
    echo [OK] PuTTY is installed
) else (
    echo [WARNING] PuTTY is not installed
)

echo.
echo ========================================
echo Installation Complete!
echo ========================================
echo.
echo Next steps:
echo   1. Connect your Arduino Mega2560
echo   2. Run: check-port-arduino.bat
echo   3. Run: all-arduino.bat
echo   4. Run: putty-serial.bat
echo.
echo Quick reference:
echo   all-arduino.bat    - Compile and upload
echo   putty-serial.bat   - Serial monitor
echo.
echo See README.md for more information
echo.
pause