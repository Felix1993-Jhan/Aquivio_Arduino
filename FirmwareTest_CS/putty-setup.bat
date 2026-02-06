@echo off
chcp 65001 >nul
cls
echo ========================================
echo PuTTY 設定說明
echo ========================================
echo.
echo 問題：
echo   1. 看不到輸入的字
echo   2. 自動傳送（沒有按 Enter）
echo.
echo 解決方法：
echo ========================================
echo.
echo 方法 1：使用 PuTTY 設定
echo ----------------------------------------
echo 1. 開啟 PuTTY
echo 2. 在左側選單找到：Terminal
echo 3. 設定以下選項：
echo    [X] Local echo: Force on
echo    [X] Local line editing: Force on
echo.
echo 4. 在左側選單找到：Connection ^> Serial
echo 5. 設定：
echo    Serial line: COM3
echo    Speed: 115200
echo    Data bits: 8
echo    Stop bits: 1
echo    Parity: None
echo    Flow control: None
echo.
echo 6. 點擊 "Open" 連接
echo.
echo ========================================
echo.
echo 方法 2：使用 Arduino IDE 序列埠監控器
echo ----------------------------------------
echo 這是最簡單的方法！
echo 1. 開啟 Arduino IDE
echo 2. 工具 ^> 序列埠監控器
echo 3. 設定鮑率為 115200
echo 4. 在上方輸入框輸入指令
echo 5. 按 Enter 或點擊 "傳送"
echo.
echo 優點：
echo   - 可以看到輸入的字
echo   - 按 Enter 才傳送
echo   - 輸入和輸出分開顯示
echo.
echo ========================================
echo.
echo 方法 3：使用我們建立的 PowerShell 監控器
echo ----------------------------------------
echo 執行：
echo   .\monitor-interactive.bat
echo.
echo (如果這個檔案不存在，我們可以重新建立)
echo.
echo ========================================
echo.
pause