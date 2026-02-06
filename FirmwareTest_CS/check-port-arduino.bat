@echo off
chcp 65001 >nul
cls
echo ========================================
echo Check Arduino Boards and Serial Ports
echo ========================================
echo.

arduino-cli.exe board list

echo.
echo Please note the COM port (Port) shown above
echo Then modify the COMPORT variable in these files:
echo   - upload-arduino.bat
echo   - monitor-arduino.bat
echo   - all-arduino.bat
echo.
pause
