"""
Serial Parser for TouchDesigner
================================
解析 Arduino Serial 數據並更新 CHOP 節點

數據格式：
W:0,S:0,A:0,D:0,D1:45,D2:67,D3:89,D4:34,D5:56,D6:78

使用方式：
1. 在 TouchDesigner 中新增 DAT Execute
2. 將此腳本內容貼到 onRowChange 區域
"""

def onRowChange(dat, rows, cols):
    """
    當 Serial DAT 收到新數據時觸發
    
    Parameters:
        dat: Serial DAT 節點
        rows: 變更的行索引列表
        cols: 變更的列索引列表
    """
    if len(rows) == 0:
        return
    
    # 取得最新一行數據
    line = dat[rows[-1], 0].val
    
    # 忽略註解行和空行
    if line.startswith('#') or len(line.strip()) == 0:
        return
    
    # 解析數據
    try:
        data = parse_serial_data(line)
        
        if data:
            update_sensor_chop(data)
            
    except Exception as e:
        # 可選：記錄錯誤到 Text DAT
        error_log = op('error_log')
        if error_log:
            error_log.text = f"解析錯誤: {e}\n原始數據: {line}"
        print(f"[Serial Parser] 錯誤: {e}")


def parse_serial_data(line):
    """
    解析 Serial 數據字串
    
    Parameters:
        line: 原始數據字串
        
    Returns:
        dict: 解析後的數據字典
    """
    data = {}
    pairs = line.strip().split(',')
    
    for pair in pairs:
        if ':' in pair:
            key, value = pair.split(':')
            key = key.strip()
            value = value.strip()
            
            # 嘗試轉換為整數
            try:
                data[key] = int(value)
            except ValueError:
                # 如果無法轉換，保持字串
                data[key] = value
    
    return data


def update_sensor_chop(data):
    """
    更新 sensor_data Constant CHOP
    
    Parameters:
        data: 解析後的數據字典
    """
    sensor_chop = op('sensor_data')
    
    if not sensor_chop:
        print("[Serial Parser] 找不到 'sensor_data' CHOP！")
        return
    
    # 更新傾斜開關狀態
    sensor_chop.par.const0 = data.get('W', 0)  # 前傾
    sensor_chop.par.const1 = data.get('S', 0)  # 後傾
    sensor_chop.par.const2 = data.get('A', 0)  # 左傾
    sensor_chop.par.const3 = data.get('D', 0)  # 右傾
    
    # 更新距離感測器數值
    sensor_chop.par.const4 = data.get('D1', 0)
    sensor_chop.par.const5 = data.get('D2', 0)
    sensor_chop.par.const6 = data.get('D3', 0)
    sensor_chop.par.const7 = data.get('D4', 0)
    sensor_chop.par.const8 = data.get('D5', 0)
    sensor_chop.par.const9 = data.get('D6', 0)


# ================== 測試用 ==================
if __name__ == '__main__':
    # 測試解析函數
    test_line = "W:1,S:0,A:0,D:0,D1:45,D2:67,D3:89,D4:34,D5:56,D6:78"
    result = parse_serial_data(test_line)
    print("測試結果:", result)
