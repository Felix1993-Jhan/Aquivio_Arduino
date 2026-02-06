@echo off
chcp 65001 >nul
cls
echo ========================================
echo Arduino Mega2560 - Serial Monitor
echo (FirmwareTestBodyDoor_CS)
echo ========================================
echo.

REM Change COM3 to your actual COM port
set COMPORT=COM3

echo Connecting to %COMPORT% (115200 baud)...
echo Press Ctrl+C to exit
echo.

arduino-cli.exe monitor -p %COMPORT% -c baudrate=115200

pause
