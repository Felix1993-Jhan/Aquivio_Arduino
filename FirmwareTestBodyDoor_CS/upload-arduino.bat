@echo off
chcp 65001 >nul
cls
echo ========================================
echo Arduino Mega2560 - Upload
echo (FirmwareTestBodyDoor_CS)
echo ========================================
echo.

REM Change COM3 to your actual COM port
set COMPORT=COM3

echo Uploading to %COMPORT%...
echo.

arduino-cli.exe upload -p %COMPORT% --fqbn arduino:avr:mega:cpu=atmega2560 .

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Upload successful!
) else (
    echo.
    echo Upload failed, please check:
    echo   1. Arduino is connected
    echo   2. COM port is correct (currently: %COMPORT%)
    echo   3. No other program is using the serial port
    echo.
    echo To change COM port, edit this file (upload-arduino.bat)
)

echo.
pause
