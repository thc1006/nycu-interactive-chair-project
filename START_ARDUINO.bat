@echo off
chcp 65001 > nul
echo ===============================================
echo   懸浮椅體感互動系統 - Arduino 啟動程式
echo ===============================================
echo.

set ARDUINO_CLI="C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
set PROJECT_PATH=C:\Users\thc1006\Desktop\interactive-chair-project
set COM_PORT=COM3

echo [1/3] 檢測 Arduino 連接...
powershell -Command "[System.IO.Ports.SerialPort]::getportnames()" | findstr %COM_PORT% > nul
if errorlevel 1 (
    echo     ✗ 錯誤：找不到 %COM_PORT%
    echo     請確認 Arduino UNO 已連接
    pause
    exit /b 1
)
echo     ✓ 發現 %COM_PORT%

echo.
echo [2/3] 編譯主程式...
%ARDUINO_CLI% compile --fqbn arduino:avr:uno "%PROJECT_PATH%\arduino\main"
if errorlevel 1 (
    echo     ✗ 編譯失敗
    pause
    exit /b 1
)
echo     ✓ 編譯成功

echo.
echo [3/3] 上傳到 Arduino...
%ARDUINO_CLI% upload -p %COM_PORT% --fqbn arduino:avr:uno "%PROJECT_PATH%\arduino\main"
if errorlevel 1 (
    echo     ✗ 上傳失敗
    pause
    exit /b 1
)
echo     ✓ 上傳成功

echo.
echo ===============================================
echo   ✓ Arduino 已準備就緒！
echo ===============================================
echo.
echo 下一步：
echo   1. 打開 TouchDesigner 2023
echo   2. 執行 touchdesigner\td_auto_setup.py 腳本
echo   3. 或按照 touchdesigner\TD_SETUP_GUIDE.md 手動設定
echo.
pause
