# ============================================================
# TouchDesigner Serial Parser Script
# ============================================================
#
# 將此腳本放入 DAT Execute 的 onTableChange 函數
#
# ============================================================

def onTableChange(dat):
    """
    解析 Arduino Serial 數據
    格式: W:0,S:0,A:0,D:0,D1:45,D2:67,D3:89,D4:34,D5:56,D6:78
    """
    if dat.numRows == 0:
        return
    
    line = dat[dat.numRows - 1, 0].val
    
    # 跳過註解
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
        if const is None:
            print("Error: constant1 not found!")
            return
        
        # 傾斜開關 (0 或 1)
        const.par.value0 = values.get('W', 0)
        const.par.value1 = values.get('S', 0)
        const.par.value2 = values.get('A', 0)
        const.par.value3 = values.get('D', 0)
        
        # 距離感測器 (2-100 cm)
        const.par.value4 = values.get('D1', 100)
        const.par.value5 = values.get('D2', 100)
        const.par.value6 = values.get('D3', 100)
        const.par.value7 = values.get('D4', 100)
        const.par.value8 = values.get('D5', 100)
        const.par.value9 = values.get('D6', 100)
        
    except Exception as e:
        pass
