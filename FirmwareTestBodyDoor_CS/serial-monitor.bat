@echo off
chcp 65001 >nul
cls
echo ========================================
echo Arduino 序列埠監控器
echo ========================================
echo.

REM 檢查 Python 是否安裝
python --version >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo Python 未安裝或未加入 PATH
    echo.
    echo 請使用 Arduino IDE 的序列埠監控器：
    echo   1. 開啟 Arduino IDE
    echo   2. 工具 ^> 序列埠監控器
    echo   3. 設定鮑率為 115200
    echo.
    pause
    exit /b 1
)

REM 檢查 pyserial 是否安裝
python -c "import serial" >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo 正在安裝 pyserial...
    python -m pip install pyserial
    if %ERRORLEVEL% NEQ 0 (
        echo.
        echo 安裝失敗！
        echo 請使用 Arduino IDE 的序列埠監控器
        pause
        exit /b 1
    )
)

echo 啟動監控器...
echo.
python serial-monitor.py

pause
