# 除錯指南 (Troubleshooting)

## 快速診斷

```
問題 → 檢查項目
────────────────────────────────────────────────
Arduino 沒亮燈 → USB 線、電源
Serial 沒數據 → Baud Rate、COM Port
水銀開關不穩 → 10kΩ 下拉電阻
HC-SR04 異常 → TRIG/ECHO 接線、供電
TD 沒收到數據 → 關閉 Arduino Serial Monitor
```

## 1. Arduino 問題

### 程式無法上傳
- 確認 Board 選擇 Arduino UNO
- 確認 Port 正確
- 按 Reset 按鈕後立即上傳

### Serial Monitor 沒數據
- Baud Rate 設為 115200
- 確認 TX LED 有閃爍
- 按 Reset 按鈕

### 水銀開關讀數不穩定
```
✓ 確認 10kΩ 下拉電阻已接好
✓ 杜邦線插緊
✓ 增加消抖時間
```

### HC-SR04 距離異常
```
✓ TRIG 和 ECHO 沒有接反
✓ 所有 TRIG 接到 D6
✓ 各 ECHO 獨立接到 D7-D12
✓ 供電穩定 (可加 100μF 電容)
```

## 2. TouchDesigner 問題

### Serial DAT 沒數據
1. **關閉 Arduino IDE 的 Serial Monitor**
2. 確認 COM Port 正確
3. 確認 Baud Rate = 115200
4. 重新啟動 TD

### Constant CHOP 不更新
1. DAT Execute 的 Active 開啟
2. Python 語法正確
3. 節點名稱是 `constant1`
4. Alt+T 查看錯誤訊息

### 沒有聲音
1. Audio Device Out 選對音效卡
2. 音檔路徑正確
3. Multiply CHOP 音量不為 0

## 3. 接線問題

### 水銀開關電路

```
正確:
  5V ─── [水銀開關] ───┬─── D2
                      │
                    [10kΩ]
                      │
                     GND

錯誤 (沒有下拉電阻):
  5V ─── [水銀開關] ─── D2  ← 會浮動!
```

### HC-SR04 電路

```
正確:
  VCC ─── 5V
  GND ─── GND
  TRIG ─── D6 (共用)
  ECHO ─── D7/D8/D9/D10/D11/D12

錯誤:
  TRIG 和 ECHO 接反
  ECHO 沒有各自獨立
```
