# 除錯指南

## 🔍 快速診斷流程圖

```
問題發生
    │
    ├─→ Serial 無輸出？
    │       │
    │       ├─→ 檢查 USB 連接
    │       ├─→ 確認 COM Port 正確
    │       └─→ 重新上傳程式
    │
    ├─→ 水銀開關不穩定？
    │       │
    │       ├─→ 檢查 10kΩ 下拉電阻
    │       ├─→ 確認接線牢固
    │       └─→ 更換水銀開關
    │
    ├─→ 超音波讀數異常？
    │       │
    │       ├─→ 檢查 Trig/Echo 接線
    │       ├─→ 增加感測器間距
    │       └─→ 避免反射面干擾
    │
    └─→ TouchDesigner 連接失敗？
            │
            ├─→ 關閉 Arduino IDE Serial Monitor
            ├─→ 確認 Baud Rate = 115200
            └─→ 檢查 COM Port 設定
```

---

## 🔧 Arduino 問題

### 問題 1：上傳失敗

**症狀**：Arduino IDE 顯示 "avrdude: stk500_getsync()" 錯誤

**解決方案**：
1. 確認選擇正確的 Board (Arduino UNO)
2. 確認選擇正確的 Port
3. 斷開 D0/D1 上的任何連接（這些是 Serial 引腳）
4. 按下 Arduino 的 Reset 按鈕重試

### 問題 2：Serial 無數據

**症狀**：Serial Monitor 完全空白

**解決方案**：
1. 確認 Baud Rate 設定為 115200
2. 確認已成功上傳程式
3. 按 Arduino Reset 按鈕
4. 更換 USB 線

### 問題 3：水銀開關訊號浮動

**症狀**：水平放置時，狀態在 0/1 之間快速跳動

**原因**：缺少下拉電阻

**解決方案**：
```
正確接線：

5V ──────────────────────┐
                         │
                    ┌────┴────┐
                    │  水銀開關 │
                    └────┬────┘
                         │
Arduino Dx ──────────────┼─────→ 訊號輸入
                         │
                      ╔══╧══╗
                      ║10kΩ ║ ← 必須有這個電阻！
                      ╚══╤══╝
                         │
GND ─────────────────────┘
```

### 問題 4：超音波讀數為 0

**症狀**：所有距離感測器都顯示 0

**可能原因**：
1. Trigger 引腳未連接
2. Echo 引腳接錯
3. 電源問題

**解決方案**：
1. 確認 D6 連接到所有 HC-SR04 的 Trig
2. 確認 D7-D12 分別連接到 Echo 1-6
3. 確認 5V 和 GND 連接正確

### 問題 5：超音波讀數不穩定

**症狀**：數值跳動很大

**可能原因**：
1. 感測器之間互相干擾
2. 軟質表面反射不良
3. 電源不穩定

**解決方案**：
1. 增加感測器間距（>10cm）
2. 使用硬質平面作為偵測目標
3. 增加濾波點數（修改 FILTER_SIZE）

---

## 🖥️ TouchDesigner 問題

### 問題 1：Serial DAT 無法連接

**症狀**：Port 下拉選單為空或無法選擇

**解決方案**：
1. ⚠️ **關閉 Arduino IDE 的 Serial Monitor**（最常見原因）
2. 確認 Arduino 已連接並被系統識別
3. 在 Windows 裝置管理員中確認 COM Port
4. 重新啟動 TouchDesigner

### 問題 2：數據不更新

**症狀**：Serial DAT 有數據，但 sensor_data CHOP 不變

**解決方案**：
1. 確認 DAT Execute 已正確連接到 Serial DAT
2. 確認 sensor_data CHOP 存在且名稱正確
3. 檢查 Python 腳本是否有語法錯誤
4. 在 Textport 中查看錯誤訊息

### 問題 3：Python 腳本錯誤

**症狀**：Textport 顯示 Python 錯誤訊息

**常見錯誤**：

```python
# 錯誤 1: 節點不存在
NameError: name 'op' is not defined
# → 確認在 TouchDesigner 環境中執行

# 錯誤 2: 索引錯誤
IndexError: list index out of range
# → 確認 sensor_data CHOP 有足夠的通道

# 錯誤 3: 數值轉換失敗
ValueError: invalid literal for int()
# → Serial 數據格式不正確
```

### 問題 4：音頻無輸出

**症狀**：系統運作正常但沒有聲音

**解決方案**：
1. 檢查 Audio Device Out CHOP 的設備設定
2. 確認 Channel Mask 正確
3. 檢查系統音量
4. 確認音頻檔案已正確載入

---

## 📊 除錯工具

### Arduino Serial Monitor

監控 Arduino 輸出的最簡單方式：

1. 打開 Arduino IDE
2. 工具 → Serial Monitor
3. 設定 Baud Rate = 115200
4. 觀察輸出格式是否正確

### TouchDesigner Textport

查看 Python 錯誤和除錯訊息：

1. 在 TouchDesigner 中按 `Alt + T`
2. 查看錯誤訊息
3. 使用 `print()` 輸出除錯資訊

### 除錯模式

在 Arduino 程式中啟用除錯模式：

```cpp
// 在程式開頭加入
#define DEBUG_MODE

// 然後可以使用
#ifdef DEBUG_MODE
    printDebugInfo();
#endif
```

---

## 🆘 緊急備援方案

如果硬體完全故障，可以使用 TouchDesigner 的 Keyboard CHOP 模擬輸入：

### 設定 Keyboard 模擬

1. 新增 `Keyboard In CHOP`
2. 設定要監聽的按鍵：w, s, a, d, 1, 2, 3, 4, 5, 6
3. 使用 `Select CHOP` 選擇需要的通道
4. 連接到狀態機替代 sensor_data

### 按鍵對應

| 按鍵 | 功能 |
|------|------|
| W | 前傾 |
| S | 後傾 |
| A | 左傾 |
| D | 右傾 |
| 1-6 | 模擬距離感測器（按住=近，放開=遠）|

---

## 📋 接線檢查清單

### 電源確認
- [ ] Arduino 5V → 麵包板 + 軌
- [ ] Arduino GND → 麵包板 - 軌
- [ ] 所有 VCC 連接到 5V
- [ ] 所有 GND 連接到 GND

### 水銀開關
- [ ] D2 ← 右傾 + 10kΩ
- [ ] D3 ← 左傾 + 10kΩ
- [ ] D4 ← 後傾 + 10kΩ
- [ ] D5 ← 前傾 + 10kΩ
- [ ] 4 顆下拉電阻都接好

### HC-SR04
- [ ] D6 → 所有 Trigger（共用）
- [ ] D7 ← Echo #1
- [ ] D8 ← Echo #2
- [ ] D9 ← Echo #3
- [ ] D10 ← Echo #4
- [ ] D11 ← Echo #5
- [ ] D12 ← Echo #6

---

*文件版本: 2.0*
*更新日期: 2025-11-26*
