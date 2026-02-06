@echo off
chcp 65001 >nul
cls
echo ========================================
echo Arduino Mega2560 - Build
echo (FirmwareTestBodyDoor_CS)
echo ========================================
echo.

arduino-cli.exe compile --fqbn arduino:avr:mega:cpu=atmega2560 .

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful!
) else (
    echo.
    echo Build failed, please check error messages
)

echo.
pause
