# TouchDesigner 設定指南

## 快速設定步驟

### 步驟 1: 建立 Serial 接收

1. 按 `Tab` → 輸入 `serial` → 選擇 **Serial DAT**
2. 設定參數：
   - **Port**: 選擇 Arduino 的 COM Port
   - **Baud Rate**: 115200
   - **Row/Callback Format**: One Per Line

### 步驟 2: 建立數據儲存

1. 按 `Tab` → 輸入 `constant` → 選擇 **Constant CHOP**
2. 設定 **Number of Channels**: 10
3. 重新命名通道：
   - chan0 → tilt_w
   - chan1 → tilt_s
   - chan2 → tilt_a
   - chan3 → tilt_d
   - chan4 → dist_1
   - chan5 → dist_2
   - chan6 → dist_3
   - chan7 → dist_4
   - chan8 → dist_5
   - chan9 → dist_6

### 步驟 3: 建立解析腳本

1. 按 `Tab` → 輸入 `datexec` → 選擇 **DAT Execute DAT**
2. 連接 Serial DAT → DAT Execute
3. 雙擊編輯，貼上以下程式碼：

```python
def onTableChange(dat):
    if dat.numRows == 0:
        return
    
    line = dat[dat.numRows-1, 0].val
    
    if line.startswith('#'):
        return
    
    try:
        parts = line.strip().split(',')
        values = {}
        for part in parts:
            if ':' in part:
                key, val = part.split(':')
                values[key.strip()] = float(val.strip())
        
        const = op('constant1')
        if const:
            const.par.value0 = values.get('W', 0)
            const.par.value1 = values.get('S', 0)
            const.par.value2 = values.get('A', 0)
            const.par.value3 = values.get('D', 0)
            const.par.value4 = values.get('D1', 0)
            const.par.value5 = values.get('D2', 0)
            const.par.value6 = values.get('D3', 0)
            const.par.value7 = values.get('D4', 0)
            const.par.value8 = values.get('D5', 0)
            const.par.value9 = values.get('D6', 0)
    except:
        pass
```

### 步驟 4: 建立狀態邏輯

詳見 `td_python_scripts/audio_logic.py`

---

## 節點結構圖

```
[Serial DAT] → [DAT Execute] → [Constant CHOP]
                                     │
                    ┌────────────────┼────────────────┐
                    │                │                │
              [Select CHOP]    [Select CHOP]    [Logic CHOP]
              (傾斜訊號)        (距離訊號)       (狀態判斷)
                    │                │                │
              [Timer CHOP]     [Math CHOP]      [And CHOP]
              (3-5秒漸變)      (距離→音量)     (啟用判斷)
                    │                │                │
              [Cross CHOP]   [Multiply CHOP]        │
              (背景音漸變)    (音量閘門)             │
                    │                │                │
                    └────────┬───────┴────────────────┘
                             │
                      [Merge CHOP]
                      (7聲道合併)
                             │
                    [Audio Device Out]
```

---

## 常見問題

### Q: Serial DAT 沒有數據？

1. 確認 Arduino 程式已上傳
2. 確認 COM Port 正確
3. **關閉 Arduino IDE 的 Serial Monitor**（會佔用 Port）
4. 重新選擇 Port

### Q: Constant CHOP 不更新？

1. 確認 DAT Execute 的 Active 已開啟
2. 確認 Python 語法正確
3. 確認節點名稱為 `constant1`
4. 按 `Alt+T` 打開 Textport 查看錯誤

### Q: 沒有聲音輸出？

1. 確認 Audio Device Out 選擇了正確的音效卡
2. 確認音檔路徑正確
3. 確認 Multiply CHOP 的音量不是 0
