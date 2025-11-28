"""
State Machine for TouchDesigner
================================
控制懸浮椅互動系統的狀態轉換

狀態定義：
    IDLE (0)      - 初始狀態，播放初始背景音
    TILTING (1)   - 傾斜中，背景音漸變
    EXPLORING (2) - 探索中，頭部位置控制前景音

使用方式：
1. 在 TouchDesigner 中新增 CHOP Execute
2. 將此腳本內容貼到 onValueChange 區域
3. 連接 sensor_data CHOP 作為輸入
"""

# ================== 全域狀態 ==================

class StateMachine:
    """狀態機類別"""
    
    # 狀態常數
    IDLE = 0
    TILTING = 1
    EXPLORING = 2
    
    # 傾斜方向常數
    DIR_NONE = 0
    DIR_FORWARD = 1   # W
    DIR_BACKWARD = 2  # S
    DIR_LEFT = 3      # A
    DIR_RIGHT = 4     # D
    
    def __init__(self):
        self.current_state = self.IDLE
        self.tilt_direction = self.DIR_NONE
        self.prev_tilt_state = [0, 0, 0, 0]
    
    def update(self, tilt_w, tilt_s, tilt_a, tilt_d, timer_done):
        """
        更新狀態機
        
        Parameters:
            tilt_w: 前傾狀態 (0/1)
            tilt_s: 後傾狀態 (0/1)
            tilt_a: 左傾狀態 (0/1)
            tilt_d: 右傾狀態 (0/1)
            timer_done: 計時器是否完成 (bool)
            
        Returns:
            tuple: (新狀態, 傾斜方向, 是否需要啟動計時器)
        """
        any_tilt = tilt_w or tilt_s or tilt_a or tilt_d
        start_timer = False
        
        if self.current_state == self.IDLE:
            # IDLE → TILTING: 偵測到傾斜
            if any_tilt:
                self.tilt_direction = self._get_direction(tilt_w, tilt_s, tilt_a, tilt_d)
                self.current_state = self.TILTING
                start_timer = True
                
        elif self.current_state == self.TILTING:
            # TILTING → EXPLORING: 回正且計時完成
            if timer_done and not any_tilt:
                self.current_state = self.EXPLORING
            # 傾斜方向改變時更新
            elif any_tilt:
                new_dir = self._get_direction(tilt_w, tilt_s, tilt_a, tilt_d)
                if new_dir != self.tilt_direction:
                    self.tilt_direction = new_dir
                    start_timer = True
                    
        elif self.current_state == self.EXPLORING:
            # EXPLORING → TILTING: 再次傾斜
            if any_tilt:
                self.tilt_direction = self._get_direction(tilt_w, tilt_s, tilt_a, tilt_d)
                self.current_state = self.TILTING
                start_timer = True
        
        return (self.current_state, self.tilt_direction, start_timer)
    
    def _get_direction(self, w, s, a, d):
        """取得傾斜方向 (優先順序: W > S > A > D)"""
        if w: return self.DIR_FORWARD
        if s: return self.DIR_BACKWARD
        if a: return self.DIR_LEFT
        if d: return self.DIR_RIGHT
        return self.DIR_NONE
    
    def reset(self):
        """重置狀態機"""
        self.current_state = self.IDLE
        self.tilt_direction = self.DIR_NONE


# 全域狀態機實例
_state_machine = StateMachine()


# ================== TouchDesigner 回調 ==================

def onValueChange(channel, sampleIndex, val, prev):
    """
    當輸入 CHOP 數值變化時觸發
    """
    global _state_machine
    
    # 取得感測器數據
    sensor = op('sensor_data')
    if not sensor:
        return
    
    tilt_w = int(sensor['tilt_w'].eval())
    tilt_s = int(sensor['tilt_s'].eval())
    tilt_a = int(sensor['tilt_a'].eval())
    tilt_d = int(sensor['tilt_d'].eval())
    
    # 取得計時器狀態
    timer = op('fade_timer')
    timer_done = False
    if timer:
        timer_done = timer['timer_fraction'].eval() >= 1.0
    
    # 更新狀態機
    state, direction, start_timer = _state_machine.update(
        tilt_w, tilt_s, tilt_a, tilt_d, timer_done
    )
    
    # 更新輸出
    state_out = op('state_data')
    if state_out:
        state_out.par.const0 = state      # 當前狀態
        state_out.par.const1 = direction  # 傾斜方向
    
    # 啟動計時器
    if start_timer and timer:
        timer.par.start.pulse()


def onPulse(par):
    """處理 Pulse 參數"""
    if par.name == 'Reset':
        _state_machine.reset()
        print("[State Machine] 已重置")


# ================== 輔助函數 ==================

def get_state_name(state):
    """取得狀態名稱"""
    names = {
        StateMachine.IDLE: "IDLE",
        StateMachine.TILTING: "TILTING", 
        StateMachine.EXPLORING: "EXPLORING"
    }
    return names.get(state, "UNKNOWN")


def get_direction_name(direction):
    """取得方向名稱"""
    names = {
        StateMachine.DIR_NONE: "NONE",
        StateMachine.DIR_FORWARD: "FORWARD (W)",
        StateMachine.DIR_BACKWARD: "BACKWARD (S)",
        StateMachine.DIR_LEFT: "LEFT (A)",
        StateMachine.DIR_RIGHT: "RIGHT (D)"
    }
    return names.get(direction, "UNKNOWN")


# ================== 測試用 ==================

if __name__ == '__main__':
    sm = StateMachine()
    
    # 測試狀態轉換
    print("初始狀態:", get_state_name(sm.current_state))
    
    # 模擬前傾
    state, dir, start = sm.update(1, 0, 0, 0, False)
    print(f"前傾後: {get_state_name(state)}, 方向: {get_direction_name(dir)}")
    
    # 模擬計時完成並回正
    state, dir, start = sm.update(0, 0, 0, 0, True)
    print(f"回正後: {get_state_name(state)}, 方向: {get_direction_name(dir)}")
