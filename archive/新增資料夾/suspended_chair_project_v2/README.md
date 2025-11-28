# 🎵 懸浮椅體感互動音樂系統 v2

> Arduino UNO + TouchDesigner + VCV Rack 藝術互動裝置

---

## 📋 快速開始

### 步驟 1: 測試水銀開關

```bash
# 上傳測試程式
arduino/test_sensors/test_tilt_switch.ino

# 打開 Serial Monitor (115200 baud)
# 傾斜測試，確認 W/S/A/D 正常
```

### 步驟 2: 測試 HC-SR04

```bash
# 上傳測試程式
arduino/test_sensors/test_hcsr04.ino

# 打開 Serial Monitor (115200 baud)
# 手靠近感測器，確認距離變化
```

### 步驟 3: 上傳主程式

```bash
# 上傳主程式
arduino/main_hcsr04/main_hcsr04.ino

# 確認輸出格式:
# W:0,S:0,A:0,D:0,D1:45,D2:67,D3:89,D4:34,D5:56,D6:78
```

### 步驟 4: 設定 TouchDesigner

參考 `touchdesigner/td_setup_guide.md`

---

## 🔌 接線圖

```
                    ARDUINO UNO
                    ┌───────────────────┐
                    │                   │
              USB ──┤                5V ├──→ 所有感測器 VCC
                    │               GND ├──→ 所有感測器 GND
                    │                   │
    水銀開關 W ─────┤ D2                │
    水銀開關 S ─────┤ D3                │
    水銀開關 A ─────┤ D4                │
    水銀開關 D ─────┤ D5                │
                    │                   │
    共用 TRIGGER ───┤ D6                │
                    │                   │
    ECHO #1 ────────┤ D7                │
    ECHO #2 ────────┤ D8                │
    ECHO #3 ────────┤ D9                │
    ECHO #4 ────────┤ D10               │
    ECHO #5 ────────┤ D11               │
    ECHO #6 ────────┤ D12               │
                    │                   │
                    └───────────────────┘

水銀開關接法:
    5V ─── [水銀開關] ───┬─── Arduino D2/D3/D4/D5
                        │
                      [10kΩ]
                        │
                       GND

HC-SR04 接法:
    VCC ─── 5V
    GND ─── GND
    TRIG ─── D6 (所有感測器共用)
    ECHO ─── D7/D8/D9/D10/D11/D12 (每個感測器獨立)
```

---

## 📁 專案結構

```
suspended_chair_project_v2/
├── CLAUDE.md                    ← Claude Code 配置
├── README.md                    ← 本文件
│
├── arduino/
│   ├── main_hcsr04/            ← 主程式
│   └── test_sensors/           ← 測試程式
│
├── touchdesigner/
│   ├── td_setup_guide.md       ← TD 設定指南
│   └── td_python_scripts/      ← Python 腳本
│
├── docs/                        ← 文件
├── wiring_diagrams/            ← 接線圖
└── 3d_model/                   ← 3D 模型
```

---

## 🔧 硬體清單

| 零件 | 數量 | 備註 |
|------|------|------|
| Arduino UNO | 1 | |
| 水銀開關 SW-520D | 4 | 傾斜偵測 |
| 10kΩ 電阻 | 4 | 下拉電阻 |
| HC-SR04 | 6 | 超音波感測器 |
| 麵包板 | 1-2 | |
| 杜邦線 | ~40 | |
| USB 線 | 1 | |

---

## ❗ 常見問題

### Serial 沒有數據？
1. 確認 Baud Rate = 115200
2. 關閉 Arduino IDE 的 Serial Monitor
3. 確認 COM Port 正確

### 水銀開關不穩定？
1. 確認 10kΩ 下拉電阻已接好
2. 固定開關避免晃動

### HC-SR04 距離異常？
1. 確認 TRIG/ECHO 沒有接反
2. 確認供電穩定
3. 避免感測器互相干擾

---

## 📄 授權

教育用途，歡迎使用與修改。

**建立日期:** 2025-11-26
