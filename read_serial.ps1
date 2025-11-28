$p = New-Object System.IO.Ports.SerialPort COM3,115200,None,8,One
$p.Open()
Start-Sleep -Milliseconds 2000
Write-Host "=== 水銀開關測試 (水平狀態) ==="
for($i=0; $i -lt 30; $i++) {
    if($p.BytesToRead -gt 0) {
        $p.ReadLine()
    }
    Start-Sleep -Milliseconds 250
}
$p.Close()
