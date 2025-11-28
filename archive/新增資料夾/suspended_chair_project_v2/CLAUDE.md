# CLAUDE.md - 懸浮椅體感互動音樂系統 v2

## 專案概述

這是一個藝術互動裝置專案，使用 **Arduino UNO + TouchDesigner + VCV Rack** 建立體感音樂系統。
使用者坐在懸浮椅上，透過身體傾斜控制背景音，頭部移動控制前景音。

**硬體方案：Arduino UNO + 4個水銀開關 + 6個 HC-SR04 超音波感測器**

---

## 專案結構

```
suspended_chair_project_v2/
├── CLAUDE.md                          # 本文件 - Claude Code 配置
├── README.md                          # 專案總覽與快速開始
│
├── arduino/
│   ├── main_hcsr04/                   # 主程式 (HC-SR04 超音波版)
│   │   └── main_hcsr04.ino
│   └── test_sensors/                  # 感測器測試程式
│       ├── test_tilt_switch.ino
│       └── test_hcsr04.ino
│
├── touchdesigner/
│   ├── td_setup_guide.md              # TD 設定步驟指南
│   └── td_python_scripts/             # Python 輔助腳本
│       ├── serial_parser.py
│       └── audio_logic.py
│
├── docs/
│   ├── system_architecture.md         # 系統架構說明
│   ├── troubleshooting.md             # 除錯指南
│   └── hardware_checklist.md          # 硬體檢查清單
│
├── wiring_diagrams/
│   └── complete_system_wiring.md      # 完整系統電路圖 ⭐
│
└── 3d_model/
    ├── 25_11_26.glb                   # 3D 模型檔案
    └── model_analysis.md              # 模型分析報告
```

---

## 硬體規格

### Arduino UNO 引腳分配

```
┌─────────────────────────────────────────────────────────────┐
│                    ARDUINO UNO 引腳分配                      │
├──────────┬─────────────────────────────────────────────────┤
│   引腳   │                    功能                          │
├──────────┼─────────────────────────────────────────────────┤
│   D0     │ ⚠️ Serial RX - 不可使用                          │
│   D1     │ ⚠️ Serial TX - 不可使用                          │
├──────────┼─────────────────────────────────────────────────┤
│   D2     │ 水銀開關 W (前傾) + 10kΩ 下拉電阻               │
│   D3     │ 水銀開關 S (後傾) + 10kΩ 下拉電阻               │
│   D4     │ 水銀開關 A (左傾) + 10kΩ 下拉電阻               │
│   D5     │ 水銀開關 D (右傾) + 10kΩ 下拉電阻               │
├──────────┼─────────────────────────────────────────────────┤
│   D6     │ HC-SR04 共用 TRIGGER (輸出)                      │
├──────────┼─────────────────────────────────────────────────┤
│   D7     │ HC-SR04 #1 ECHO (輸入)                          │
│   D8     │ HC-SR04 #2 ECHO (輸入)                          │
│   D9     │ HC-SR04 #3 ECHO (輸入)                          │
│   D10    │ HC-SR04 #4 ECHO (輸入)                          │
│   D11    │ HC-SR04 #5 ECHO (輸入)                          │
│   D12    │ HC-SR04 #6 ECHO (輸入)                          │
├──────────┼─────────────────────────────────────────────────┤
│   D13    │ (可選) 狀態 LED                                  │
├──────────┼─────────────────────────────────────────────────┤
│   5V     │ 電源輸出 → 所有感測器                           │
│   GND    │ 共地 → 所有感測器 + 下拉電阻                    │
└──────────┴─────────────────────────────────────────────────┘

使用引腳總計: D2-D12 (11個) + 5V + GND
```

### 必要零件清單

| 零件 | 數量 | 規格 | 用途 |
|------|------|------|------|
| Arduino UNO | 1 | ATmega328P | 主控制器 |
| 水銀開關 | 4 | SW-520D | 傾斜偵測 (前/後/左/右) |
| 10kΩ 電阻 | 4 | 1/4W | 水銀開關下拉電阻 |
| HC-SR04 | 6 | 超音波感測器 | 頭部距離偵測 |
| 麵包板 | 1-2 | 大尺寸 | 電路連接 |
| 杜邦線 | ~40 | 公對公/公對母 | 連接用 |
| USB 線 | 1 | Type-A to B | Arduino 連接電腦 |

---

## 開發指令

### Arduino 開發

```bash
# 編譯主程式
arduino-cli compile --fqbn arduino:avr:uno arduino/main_hcsr04/

# 上傳到 Arduino (請替換 COM Port)
arduino-cli upload -p COM3 --fqbn arduino:avr:uno arduino/main_hcsr04/

# 或 Linux/Mac
arduino-cli upload -p /dev/ttyUSB0 --fqbn arduino:avr:uno arduino/main_hcsr04/

# 監控 Serial 輸出
arduino-cli monitor -p COM3 -c baudrate=115200
```

### Serial 數據格式

```
W:0,S:0,A:0,D:0,D1:45,D2:67,D3:89,D4:34,D5:56,D6:78\n
```

| 欄位 | 類型 | 範圍 | 說明 |
|------|------|------|------|
| W | int | 0-1 | 前傾 (Forward) |
| S | int | 0-1 | 後傾 (Backward) |
| A | int | 0-1 | 左傾 (Left) |
| D | int | 0-1 | 右傾 (Right) |
| D1-D6 | int | 2-100 | 距離 (cm) |

---

## 系統邏輯

### 狀態機

```
[初始狀態] ──→ 播放初始背景音 (大喇叭)
     │
     ▼ 傾斜偵測 (水銀開關觸發)
     │
[背景音漸變] ──→ 3-5秒漸變到對應方向背景音
     │
     ▼ 使用者回正 + 漸變完成
     │
[前景音啟用] ──→ 6顆小喇叭開始播放
     │
     ▼ 頭部探索 (HC-SR04 偵測距離)
     │
[音量控制] ──→ 距離近=音量大, 距離遠=音量小
     │
     ▼ 再次傾斜
     │
[關閉前景音] ──→ 回到背景音系統
```

### 背景音組別對應

| 傾斜方向 | 水銀開關 | 背景音 | 前景音組 |
|----------|----------|--------|----------|
| 初始 | 全OFF | BG_0 | - |
| 前 (W) | D2=HIGH | BG_1 | Group 1 (F1.1-F1.6) |
| 後 (S) | D3=HIGH | BG_2 | Group 2 (F2.1-F2.6) |
| 左 (A) | D4=HIGH | BG_3 | Group 3 (F3.1-F3.6) |
| 右 (D) | D5=HIGH | BG_4 | Group 4 (F4.1-F4.6) |

---

## 3D 模型資訊 (25_11_26.glb)

```
檔案大小: 9.94 MB
格式: glTF 2.0 Binary
網格數量: 576
三角形數量: 259,826
頂點數量: 186,053
材質數量: 12 (Metal + Plastic)
場景尺寸: 3.09 × 2.85 × 3.99 單位
```

---

## TouchDesigner 設定要點

### Serial CHOP 設定
- Port: 選擇 Arduino 的 COM Port
- Baud Rate: **115200**
- Read Until: `\n`

### 核心節點結構
1. **Serial DAT** → 接收 Arduino 數據
2. **DAT Execute** → Python 解析腳本
3. **Constant CHOP** (10通道) → 儲存解析數據
4. **Timer CHOP** × 4 → 計時 3-5 秒漸變
5. **Logic CHOP** → 判斷回正狀態
6. **Switch CHOP** × 6 → 切換前景音組別
7. **Multiply CHOP** × 6 → 音量控制
8. **Audio Device Out CHOP** → 7聲道輸出

---

## 常見問題

### Q: Serial 收不到資料？
```
1. 確認 COM Port 正確 (Windows: 裝置管理員)
2. 確認 Baud Rate 為 115200
3. 關閉 Arduino IDE 的 Serial Monitor (會佔用 Port)
4. 重新選擇 Port 並重啟 TD
```

### Q: 水銀開關讀數不穩定？
```
1. 確認 10kΩ 下拉電阻已正確連接
2. 程式已內建 50ms 消抖
3. 可調整 DEBOUNCE_TIME 參數
```

### Q: HC-SR04 距離跳動？
```
1. 程式已內建 3 點移動平均濾波
2. 避免感測器互相干擾 (程式輪流測量)
3. 確認供電穩定 (可加 100μF 電容)
```

### Q: 接線正確但沒反應？
```
1. 確認 Arduino 已上傳程式 (TX LED 閃爍)
2. 用 Serial Monitor 先測試輸出
3. 確認 USB 線是資料線 (非純充電線)
```

---

## 電路接線快速參考

```
Arduino UNO          感測器
────────────────────────────────────────
5V  ───────────────→  所有感測器 VCC
GND ───────────────→  所有感測器 GND + 下拉電阻

D2  ───[10kΩ]───GND   水銀開關 W (另一腳接 5V)
D3  ───[10kΩ]───GND   水銀開關 S (另一腳接 5V)
D4  ───[10kΩ]───GND   水銀開關 A (另一腳接 5V)
D5  ───[10kΩ]───GND   水銀開關 D (另一腳接 5V)

D6  ───────────────→  所有 HC-SR04 TRIG (共用)

D7  ←──────────────   HC-SR04 #1 ECHO
D8  ←──────────────   HC-SR04 #2 ECHO
D9  ←──────────────   HC-SR04 #3 ECHO
D10 ←──────────────   HC-SR04 #4 ECHO
D11 ←──────────────   HC-SR04 #5 ECHO
D12 ←──────────────   HC-SR04 #6 ECHO
```

---

## 注意事項

- ⚠️ D0/D1 是 Serial TX/RX，絕對不可用於其他用途
- ⚠️ 水銀開關必須接下拉電阻，否則讀數會浮動
- ⚠️ HC-SR04 的 TRIG 是輸出 (D6)，ECHO 是輸入 (D7-D12)
- ⚠️ 接線前先確認 Arduino 已斷電
- ⚠️ VCC 和 GND 不要接反，會燒毀感測器
