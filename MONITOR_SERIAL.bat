@echo off
chcp 65001 > nul
echo ===============================================
echo   Serial Monitor - 監控 Arduino 輸出
echo ===============================================
echo   按 Ctrl+C 停止監控
echo ===============================================
echo.

powershell -Command "$port = new-Object System.IO.Ports.SerialPort COM3,115200,None,8,One; $port.Open(); Write-Host '已連接到 COM3 (115200 baud)'; Write-Host ''; while($true) { if($port.BytesToRead -gt 0) { $port.ReadLine() } }"

pause
