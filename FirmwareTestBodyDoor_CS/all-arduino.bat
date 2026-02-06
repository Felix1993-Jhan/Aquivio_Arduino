@echo off
chcp 65001 >nul
cls
echo ========================================
echo Arduino Mega2560 - Complete Workflow
echo (FirmwareTestBodyDoor_CS)
echo ========================================
echo.

REM Change COM3 to your actual COM port
set COMPORT=COM3

echo [1/3] Compiling...
echo.
arduino-cli.exe compile --fqbn arduino:avr:mega:cpu=atmega2560 .

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo Build failed! Stopping execution
    pause
    exit /b 1
)

echo.
echo Build successful!
echo.

echo [2/3] Uploading to board (%COMPORT%)...
echo.
arduino-cli.exe upload -p %COMPORT% --fqbn arduino:avr:mega:cpu=atmega2560 .

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo Upload failed! Stopping execution
    echo.
    echo To change COM port, edit this file (all-arduino.bat)
    pause
    exit /b 1
)

echo.
echo Upload successful!
echo.

echo [3/3] Opening serial monitor...
echo Press Ctrl+C to exit
echo.

arduino-cli.exe monitor -p %COMPORT% -c baudrate=115200

pause
