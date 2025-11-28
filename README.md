# 🪑 懸浮椅體感互動音樂系統 v2.0

> 學生期末作品 - Arduino UNO + TouchDesigner + VCV Rack

## 📋 系統概述

這是一個結合懸浮椅物理裝置與數位音樂的互動系統。使用者坐在懸浮椅上，透過身體傾斜改變背景音樂，並用頭部位置控制前景音效。

### 互動流程

```
       ┌─────────────────────────────────────────────────────────┐
       │                                                         │
       │   1️⃣ 坐上椅子                                            │
       │      ↓                                                  │
       │   2️⃣ 聽到初始背景音                                       │
       │      ↓                                                  │
       │   3️⃣ 身體傾斜 → 背景音漸變 (3-5秒)                         │
       │      ↓                                                  │
       │   4️⃣ 身體回正 → 進入探索模式                               │
       │      ↓                                                  │
       │   5️⃣ 頭部靠近喇叭 → 前景音量增加                           │
       │      ↓                                                  │
       │   6️⃣ 再次傾斜 → 回到步驟 3                                │
       │                                                         │
       └─────────────────────────────────────────────────────────┘
```

---

## 🛠️ 硬體架構

```
                          ┌─────────────────┐
                          │   電腦 (USB)    │
                          │  TouchDesigner  │
                          │   + VCV Rack    │
                          └────────┬────────┘
                                   │
                              USB Cable
                                   │
           ┌───────────────────────┴───────────────────────────┐
           │                  Arduino UNO                       │
           │                                                    │
           │   ┌──────────┐              ┌──────────────────┐  │
           │   │ 水銀開關 │              │  HC-SR04 超音波  │  │
           │   │  × 4個   │              │      × 6個       │  │
           │   │ (傾斜)   │              │    (距離)        │  │
           │   └──────────┘              └──────────────────┘  │
           │                                                    │
           └────────────────────────────────────────────────────┘
                                   │
                          ┌────────┴────────┐
                          │    音效輸出      │
                          │                 │
                          │  🔊 大喇叭 ×1   │
                          │  (背景音)       │
                          │                 │
                          │  🔈 小喇叭 ×6   │
                          │  (前景音)       │
                          └─────────────────┘
```

---

## 📦 購物清單

| 品項 | 型號 | 數量 | 預估價格 (TWD) |
|------|------|------|---------------|
| Arduino | UNO R3 | 1 | 200-400 |
| 超音波感測器 | HC-SR04 | 6 | 30×6 = 180 |
| 水銀開關 | 5108 2A | 4 | 15×4 = 60 |
| 電阻 | 10kΩ 1/4W | 4 | 10 |
| 麵包板 | 830孔 | 1 | 50 |
| 杜邦線 | 公-公/公-母 | 1包 | 50 |
| USB 線 | Type-B | 1 | 30 |
| **總計** | | | **約 600-850** |

---

## 🚀 快速開始

### Step 1: 硬體接線

參考 `wiring_diagrams/COMPLETE_WIRING_DIAGRAM.md` 完成接線：

**水銀開關** (含 10kΩ 下拉電阻)
```
D2 ← 右傾 (D)
D3 ← 左傾 (A)
D4 ← 後傾 (S)
D5 ← 前傾 (W)
```

**HC-SR04 超音波**
```
D6 → 共用 Trigger
D7-D12 ← Echo #1-#6
```

### Step 2: 測試感測器

1. 上傳 `arduino/test_sensors/test_mercury_switch.ino`
2. 打開 Serial Monitor (115200 baud)
3. 傾斜水銀開關，確認數值變化

4. 上傳 `arduino/test_sensors/test_hcsr04.ino`
5. 將手掌放在感測器前，確認距離讀數

### Step 3: 上傳主程式

1. 上傳 `arduino/main/main.ino`
2. 確認 Serial 輸出格式正確：
   ```
   W:0,S:0,A:0,D:0,D1:45,D2:67,D3:89,D4:34,D5:56,D6:78
   ```

### Step 4: 設定 TouchDesigner

1. 關閉 Arduino IDE 的 Serial Monitor
2. 依照 `touchdesigner/TD_SETUP_GUIDE.md` 設定節點
3. 連接音效輸出設備

---

## 📁 專案結構

```
suspended_chair_v2/
├── 📄 CLAUDE.md                  ← Claude Code 配置
├── 📄 README.md                  ← 本檔案
│
├── 📂 arduino/
│   ├── main/
│   │   └── main.ino              ← ⭐ 主程式
│   └── test_sensors/
│       ├── test_mercury_switch.ino
│       └── test_hcsr04.ino
│
├── 📂 touchdesigner/
│   ├── TD_SETUP_GUIDE.md         ← 設定指南
│   └── td_python_scripts/
│       ├── serial_parser.py
│       └── state_machine.py
│
├── 📂 wiring_diagrams/
│   └── COMPLETE_WIRING_DIAGRAM.md  ← ⭐ 接線圖
│
├── 📂 docs/
│   ├── SYSTEM_ARCHITECTURE.md
│   └── TROUBLESHOOTING.md
│
└── 📂 assets/
    └── glb_analysis/
        └── GLB_ANALYSIS_REPORT.md  ← 3D 模型分析
```

---

## ⚠️ 重要提醒

1. **水銀開關必須加 10kΩ 下拉電阻**
2. **TouchDesigner 連接前，必須關閉 Arduino IDE 的 Serial Monitor**
3. **所有感測器必須共用 GND**
4. **HC-SR04 間距建議 >10cm 避免互相干擾**

---

## 🆘 故障排除

| 問題 | 解決方案 |
|------|---------|
| Serial 無輸出 | 檢查 USB 連接、Baud Rate = 115200 |
| 水銀開關訊號浮動 | 確認下拉電阻已安裝 |
| 超音波讀數為 0 | 檢查 Trigger/Echo 接線 |
| TouchDesigner 連接失敗 | 關閉 Arduino IDE Serial Monitor |

---

## 📊 3D 模型資訊

本專案包含一個 GLB 3D 模型檔案，可用於視覺化或進一步開發：

- **檔案**: 25_11_26.glb
- **尺寸**: 3.09m × 2.85m × 3.99m
- **複雜度**: 576 個網格, 12 種材質

詳細分析請參閱 `assets/glb_analysis/GLB_ANALYSIS_REPORT.md`

---

## 📄 授權

本專案為學生期末作品，僅供教育用途。

---

*版本 2.0 | 2025-11-26*
