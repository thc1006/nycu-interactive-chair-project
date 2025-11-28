"""
TouchDesigner 自動設定腳本
===========================
在 TouchDesigner 中執行此腳本以自動建立所有必要節點

使用方式：
1. 打開 TouchDesigner 2023
2. 按 Alt+P 打開 Textport
3. 複製此腳本內容到 Textport 並按 Enter 執行
4. 或是在 Text DAT 中貼上並點擊 Run

作者：Claude AI
版本：2.0
日期：2025-11-26
"""

def setup_suspended_chair_system():
    """建立懸浮椅互動系統的所有 TouchDesigner 節點"""

    # 取得根容器
    root = op('/')

    print("=" * 50)
    print("  懸浮椅體感互動系統 - TouchDesigner 自動設定")
    print("=" * 50)

    # ========== Step 1: 建立 Serial DAT ==========
    print("\n[1/6] 建立 Serial DAT...")

    serial_dat = root.create(serialDAT, 'serial_input')
    serial_dat.nodeX = -400
    serial_dat.nodeY = 200
    serial_dat.par.port = 'COM3'  # 根據實際 COM Port 修改
    serial_dat.par.baudrate = 115200
    serial_dat.par.databits = 8
    serial_dat.par.parity = 0  # None
    serial_dat.par.stopbits = 1
    serial_dat.par.dtr = True
    serial_dat.par.rts = False
    serial_dat.par.rowcallbackformat = 1  # One Per Line
    serial_dat.par.active = True

    print(f"    ✓ Serial DAT 已建立 (COM3, 115200)")

    # ========== Step 2: 建立 Constant CHOP (感測器數據) ==========
    print("\n[2/6] 建立 Sensor Data CHOP...")

    sensor_chop = root.create(constantCHOP, 'sensor_data')
    sensor_chop.nodeX = 0
    sensor_chop.nodeY = 200

    # 設定 10 個通道
    sensor_chop.par.const0 = 0
    sensor_chop.par.name0 = 'tilt_w'
    sensor_chop.par.const1 = 0
    sensor_chop.par.name1 = 'tilt_s'
    sensor_chop.par.const2 = 0
    sensor_chop.par.name2 = 'tilt_a'
    sensor_chop.par.const3 = 0
    sensor_chop.par.name3 = 'tilt_d'
    sensor_chop.par.const4 = 0
    sensor_chop.par.name4 = 'dist_1'
    sensor_chop.par.const5 = 0
    sensor_chop.par.name5 = 'dist_2'
    sensor_chop.par.const6 = 0
    sensor_chop.par.name6 = 'dist_3'
    sensor_chop.par.const7 = 0
    sensor_chop.par.name7 = 'dist_4'
    sensor_chop.par.const8 = 0
    sensor_chop.par.name8 = 'dist_5'
    sensor_chop.par.const9 = 0
    sensor_chop.par.name9 = 'dist_6'

    print(f"    ✓ Sensor Data CHOP 已建立 (10 通道)")

    # ========== Step 3: 建立 DAT Execute (Serial Parser) ==========
    print("\n[3/6] 建立 Serial Parser...")

    dat_exec = root.create(datexecDAT, 'serial_parser')
    dat_exec.nodeX = -200
    dat_exec.nodeY = 200
    dat_exec.par.dat = serial_dat
    dat_exec.par.rowchange = True

    # 設定 Python 腳本
    parser_script = '''def onRowChange(dat, rows, cols):
    """解析 Arduino Serial 數據"""
    if len(rows) == 0:
        return

    line = dat[rows[-1], 0].val

    # 忽略註解行
    if line.startswith('#') or len(line.strip()) == 0:
        return

    try:
        data = {}
        pairs = line.strip().split(',')
        for pair in pairs:
            if ':' in pair:
                key, value = pair.split(':')
                data[key.strip()] = int(value.strip())

        sensor_chop = op('sensor_data')
        if sensor_chop:
            sensor_chop.par.const0 = data.get('W', 0)
            sensor_chop.par.const1 = data.get('S', 0)
            sensor_chop.par.const2 = data.get('A', 0)
            sensor_chop.par.const3 = data.get('D', 0)
            sensor_chop.par.const4 = data.get('D1', 0)
            sensor_chop.par.const5 = data.get('D2', 0)
            sensor_chop.par.const6 = data.get('D3', 0)
            sensor_chop.par.const7 = data.get('D4', 0)
            sensor_chop.par.const8 = data.get('D5', 0)
            sensor_chop.par.const9 = data.get('D6', 0)
    except Exception as e:
        print(f"解析錯誤: {e}")
'''
    dat_exec.text = parser_script

    print(f"    ✓ Serial Parser 已建立")

    # ========== Step 4: 建立狀態機相關節點 ==========
    print("\n[4/6] 建立狀態機節點...")

    # State Data CHOP
    state_chop = root.create(constantCHOP, 'state_data')
    state_chop.nodeX = 200
    state_chop.nodeY = 200
    state_chop.par.const0 = 0
    state_chop.par.name0 = 'current_state'
    state_chop.par.const1 = 0
    state_chop.par.name1 = 'tilt_direction'

    # Timer CHOP (漸變計時器)
    timer_chop = root.create(timerCHOP, 'fade_timer')
    timer_chop.nodeX = 200
    timer_chop.nodeY = 100
    timer_chop.par.length = 4  # 4 秒漸變
    timer_chop.par.lengthunits = 0  # Seconds

    print(f"    ✓ State Data CHOP 已建立")
    print(f"    ✓ Fade Timer CHOP 已建立 (4 秒)")

    # ========== Step 5: 建立 CHOP Execute (狀態機) ==========
    print("\n[5/6] 建立狀態機邏輯...")

    chop_exec = root.create(chopexecuteDAT, 'state_machine')
    chop_exec.nodeX = 100
    chop_exec.nodeY = 300
    chop_exec.par.chop = sensor_chop
    chop_exec.par.valuechange = True

    state_machine_script = '''# 狀態常數
IDLE = 0
TILTING = 1
EXPLORING = 2

# 全域狀態
current_state = 0
tilt_direction = 0

def onValueChange(channel, sampleIndex, val, prev):
    global current_state, tilt_direction

    sensor = op('sensor_data')
    if not sensor:
        return

    tilt_w = int(sensor['tilt_w'].eval())
    tilt_s = int(sensor['tilt_s'].eval())
    tilt_a = int(sensor['tilt_a'].eval())
    tilt_d = int(sensor['tilt_d'].eval())

    any_tilt = tilt_w or tilt_s or tilt_a or tilt_d

    timer = op('fade_timer')
    timer_done = False
    if timer:
        timer_done = timer['timer_fraction'].eval() >= 1.0

    # 狀態轉換
    if current_state == IDLE:
        if any_tilt:
            if tilt_w: tilt_direction = 1
            elif tilt_s: tilt_direction = 2
            elif tilt_a: tilt_direction = 3
            elif tilt_d: tilt_direction = 4

            if timer:
                timer.par.start.pulse()
            current_state = TILTING

    elif current_state == TILTING:
        if timer_done and not any_tilt:
            current_state = EXPLORING

    elif current_state == EXPLORING:
        if any_tilt:
            if tilt_w: tilt_direction = 1
            elif tilt_s: tilt_direction = 2
            elif tilt_a: tilt_direction = 3
            elif tilt_d: tilt_direction = 4

            if timer:
                timer.par.start.pulse()
            current_state = TILTING

    # 更新狀態輸出
    state_out = op('state_data')
    if state_out:
        state_out.par.const0 = current_state
        state_out.par.const1 = tilt_direction
'''
    chop_exec.text = state_machine_script

    print(f"    ✓ 狀態機 CHOP Execute 已建立")

    # ========== Step 6: 建立視覺化 ==========
    print("\n[6/6] 建立視覺化節點...")

    # Null CHOP (輸出端點)
    null_sensor = root.create(nullCHOP, 'sensor_output')
    null_sensor.nodeX = 100
    null_sensor.nodeY = 200
    null_sensor.inputCHOP = sensor_chop

    null_state = root.create(nullCHOP, 'state_output')
    null_state.nodeX = 300
    null_state.nodeY = 200
    null_state.inputCHOP = state_chop

    # Text DAT 顯示狀態
    status_text = root.create(textDAT, 'status_display')
    status_text.nodeX = 400
    status_text.nodeY = 200
    status_text.text = '''狀態說明：
0 = IDLE (等待中)
1 = TILTING (傾斜中)
2 = EXPLORING (探索中)

方向說明：
0 = 無
1 = 前傾 (W)
2 = 後傾 (S)
3 = 左傾 (A)
4 = 右傾 (D)
'''

    print(f"    ✓ 視覺化節點已建立")

    # ========== 完成 ==========
    print("\n" + "=" * 50)
    print("  ✓ 設定完成！")
    print("=" * 50)
    print("""
下一步：
1. 確認 Serial DAT 的 COM Port 正確 (目前設為 COM3)
2. 確認 Arduino 已連接並運行主程式
3. 點擊 Serial DAT 並啟用 Active
4. 觀察 sensor_data CHOP 的數值變化
5. 傾斜椅子測試狀態機

如果需要音頻輸出，請手動建立：
- Audio File In CHOP (背景音 x5)
- Audio File In CHOP (前景音 x24)
- Switch CHOP (背景切換)
- Math CHOP (距離→音量映射)
- Audio Device Out CHOP
    """)

    return True

# 執行設定
if __name__ != '__main__':
    setup_suspended_chair_system()
else:
    print("請在 TouchDesigner 的 Textport 或 Text DAT 中執行此腳本")
