# TouchDesigner 設定指南

## 📋 概述

本指南說明如何在 TouchDesigner 中接收 Arduino 數據並控制音頻輸出。

### 數據格式
```
W:0,S:0,A:0,D:0,D1:45,D2:67,D3:89,D4:34,D5:56,D6:78
```

| 欄位 | 說明 | 範圍 |
|------|------|------|
| W | 前傾 | 0/1 |
| S | 後傾 | 0/1 |
| A | 左傾 | 0/1 |
| D | 右傾 | 0/1 |
| D1-D6 | 距離感測器 1-6 | 2-400 cm |

---

## 🔧 Step 1: 建立 Serial 連接

### 1.1 新增 Serial DAT

1. 在網路編輯器中按 `Tab`
2. 搜尋 `serial` → 選擇 `Serial DAT`
3. 放置到畫布上

### 1.2 設定 Serial DAT 參數

在參數面板中設定：

| 參數 | 設定值 |
|------|--------|
| **Row/Callback Format** | One Per Line |
| **Port** | 選擇 Arduino 連接的 COM Port (例如 COM3) |
| **Baud Rate** | 115200 |
| **Data Bits** | 8 |
| **Parity** | None |
| **Stop Bits** | 1 |
| **DTR** | On |
| **RTS** | Off |
| **Active** | On |

> ⚠️ **重要**：必須先關閉 Arduino IDE 的 Serial Monitor，TouchDesigner 才能連接！

### 1.3 確認連接

- Serial DAT 應該顯示接收到的數據行
- 每行格式如：`W:0,S:0,A:0,D:0,D1:45,D2:67,D3:89,D4:34,D5:56,D6:78`

---

## 🔧 Step 2: 解析 Serial 數據

### 2.1 新增 DAT Execute

1. 新增 `DAT Execute` 節點
2. 連接 Serial DAT 到 DAT Execute

### 2.2 設定 Python 腳本

在 DAT Execute 的 `onRowChange` 區域加入以下程式碼：

```python
def onRowChange(dat, rows, cols):
    """解析 Arduino Serial 數據"""
    if len(rows) == 0:
        return
    
    # 取得最新一行數據
    line = dat[rows[-1], 0].val
    
    # 忽略註解行
    if line.startswith('#'):
        return
    
    # 解析數據
    try:
        data = {}
        pairs = line.strip().split(',')
        for pair in pairs:
            if ':' in pair:
                key, value = pair.split(':')
                data[key.strip()] = int(value.strip())
        
        # 更新 Constant CHOP
        sensor_chop = op('sensor_data')
        if sensor_chop:
            # 傾斜開關
            sensor_chop.par.const0 = data.get('W', 0)  # 前傾
            sensor_chop.par.const1 = data.get('S', 0)  # 後傾
            sensor_chop.par.const2 = data.get('A', 0)  # 左傾
            sensor_chop.par.const3 = data.get('D', 0)  # 右傾
            
            # 距離感測器
            sensor_chop.par.const4 = data.get('D1', 0)
            sensor_chop.par.const5 = data.get('D2', 0)
            sensor_chop.par.const6 = data.get('D3', 0)
            sensor_chop.par.const7 = data.get('D4', 0)
            sensor_chop.par.const8 = data.get('D5', 0)
            sensor_chop.par.const9 = data.get('D6', 0)
            
    except Exception as e:
        print(f"解析錯誤: {e}")
```

---

## 🔧 Step 3: 建立感測器數據儲存

### 3.1 新增 Constant CHOP

1. 新增 `Constant CHOP`
2. 命名為 `sensor_data`
3. 設定 10 個通道

### 3.2 設定通道名稱

在參數面板中：

| 參數 | 名稱 | 說明 |
|------|------|------|
| Name 0 | tilt_w | 前傾 |
| Name 1 | tilt_s | 後傾 |
| Name 2 | tilt_a | 左傾 |
| Name 3 | tilt_d | 右傾 |
| Name 4 | dist_1 | 距離 1 |
| Name 5 | dist_2 | 距離 2 |
| Name 6 | dist_3 | 距離 3 |
| Name 7 | dist_4 | 距離 4 |
| Name 8 | dist_5 | 距離 5 |
| Name 9 | dist_6 | 距離 6 |

---

## 🔧 Step 4: 狀態機邏輯

### 狀態定義

```
IDLE (0)      → 初始狀態，播放初始背景音
TILTING (1)   → 傾斜中，背景音漸變
EXPLORING (2) → 探索中，頭部位置控制前景音
```

### 4.1 新增 CHOP Execute

建立狀態機控制邏輯：

```python
# 全域變數
current_state = 0
tilt_direction = 0
fade_progress = 0

def onValueChange(channel, sampleIndex, val, prev):
    global current_state, tilt_direction, fade_progress
    
    # 取得傾斜狀態
    tilt_w = op('sensor_data')['tilt_w'].eval()
    tilt_s = op('sensor_data')['tilt_s'].eval()
    tilt_a = op('sensor_data')['tilt_a'].eval()
    tilt_d = op('sensor_data')['tilt_d'].eval()
    
    any_tilt = tilt_w or tilt_s or tilt_a or tilt_d
    
    # 狀態轉換
    if current_state == 0:  # IDLE
        if any_tilt:
            # 記錄傾斜方向
            if tilt_w: tilt_direction = 1
            elif tilt_s: tilt_direction = 2
            elif tilt_a: tilt_direction = 3
            elif tilt_d: tilt_direction = 4
            
            # 開始漸變計時
            op('fade_timer').par.start.pulse()
            current_state = 1
            
    elif current_state == 1:  # TILTING
        # 檢查漸變是否完成
        timer_done = op('fade_timer')['timer_fraction'].eval() >= 1
        all_level = not any_tilt
        
        if timer_done and all_level:
            current_state = 2
            
    elif current_state == 2:  # EXPLORING
        if any_tilt:
            # 新的傾斜，重新開始
            if tilt_w: tilt_direction = 1
            elif tilt_s: tilt_direction = 2
            elif tilt_a: tilt_direction = 3
            elif tilt_d: tilt_direction = 4
            
            op('fade_timer').par.start.pulse()
            current_state = 1
    
    # 更新狀態輸出
    op('state_data').par.const0 = current_state
    op('state_data').par.const1 = tilt_direction
```

### 4.2 新增 Timer CHOP

1. 新增 `Timer CHOP`
2. 命名為 `fade_timer`
3. 設定 Length = 4 (秒)

---

## 🔧 Step 5: 音頻控制

### 5.1 背景音控制

使用 `Switch CHOP` 切換 5 個背景音：

1. 初始背景音
2. 前傾背景音 (W)
3. 後傾背景音 (S)
4. 左傾背景音 (A)
5. 右傾背景音 (D)

### 5.2 前景音控制

使用 `Math CHOP` 將距離映射到音量：

```
距離 10cm → 音量 1.0
距離 60cm → 音量 0.2
距離 >60cm → 音量 0.0
```

公式：
```
volume = clamp(1.0 - (distance - 10) / 50, 0.2, 1.0)
```

### 5.3 Audio Device Out CHOP

設定 7 聲道輸出：
- 聲道 1: 背景音 (全向喇叭)
- 聲道 2-7: 前景音 1-6 (6 顆小喇叭)

---

## 📊 節點連接圖

```
Serial DAT ──→ DAT Execute ──→ sensor_data (Constant CHOP)
                                    │
                                    ↓
                              CHOP Execute (狀態機)
                                    │
                    ┌───────────────┴───────────────┐
                    ↓                               ↓
              state_data                    fade_timer
              (Constant CHOP)               (Timer CHOP)
                    │                               │
                    └───────────────┬───────────────┘
                                    │
                    ┌───────────────┴───────────────┐
                    ↓                               ↓
            Background Audio                 Foreground Audio
            (Switch CHOP)                    (Math CHOP x6)
                    │                               │
                    └───────────────┬───────────────┘
                                    │
                                    ↓
                            Audio Merge CHOP
                                    │
                                    ↓
                         Audio Device Out CHOP
```

---

## 🔧 快速測試

### 使用 Keyboard CHOP 模擬輸入

如果硬體還沒準備好，可以用鍵盤模擬：

1. 新增 `Keyboard In CHOP`
2. 設定按鍵：W, S, A, D
3. 用 `Select CHOP` 選擇這 4 個通道
4. 連接到狀態機替代 sensor_data

---

## ⚠️ 常見問題

### Serial 無法連接

1. 確認 Arduino IDE 的 Serial Monitor 已關閉
2. 檢查 COM Port 是否正確
3. 確認 Baud Rate 為 115200
4. 嘗試重新拔插 USB

### 數據不更新

1. 確認 Serial DAT 的 Active = On
2. 檢查 DAT Execute 是否正確設定
3. 確認 sensor_data CHOP 存在且命名正確

### 音頻無輸出

1. 檢查 Audio Device Out 的設備設定
2. 確認 Channel Mask 設定正確
3. 檢查系統音量

---

*文件版本: 2.0*
*更新日期: 2025-11-26*
