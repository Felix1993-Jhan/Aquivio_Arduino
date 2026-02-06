@echo off
chcp 65001 >nul
cls
echo ========================================
echo Opening PuTTY Serial Monitor
echo ========================================
echo.
echo Connecting to COM3 at 115200 baud...
echo.
echo In PuTTY window, you can:
echo - Type commands and press Enter
echo - Arduino output won't interrupt your typing
echo - Close window to disconnect
echo.

REM Launch PuTTY with serial settings
putty.exe -serial COM3 -sercfg 115200,8,n,1,N

pause
