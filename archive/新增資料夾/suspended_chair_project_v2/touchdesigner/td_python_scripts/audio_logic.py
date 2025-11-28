# ============================================================
# TouchDesigner Audio Logic Helper Script
# ============================================================
#
# 控制背景音/前景音切換的狀態機
#
# ============================================================

class SystemState:
    IDLE = 0        # 初始狀態
    TILTING = 1     # 傾斜中
    EXPLORING = 2   # 頭部探索中

current_state = SystemState.IDLE
current_direction = None


def get_tilt_states():
    """取得傾斜狀態"""
    const = op('constant1')
    if const is None:
        return (0, 0, 0, 0)
    
    return (
        int(const['tilt_w']),
        int(const['tilt_s']),
        int(const['tilt_a']),
        int(const['tilt_d'])
    )


def is_centered(w, s, a, d):
    """判斷是否回正"""
    return w == 0 and s == 0 and a == 0 and d == 0


def get_active_direction(w, s, a, d):
    """取得激活的方向"""
    if w: return 'W'
    if s: return 'S'
    if a: return 'A'
    if d: return 'D'
    return None


def get_direction_index(direction):
    """方向轉索引"""
    mapping = {'W': 0, 'S': 1, 'A': 2, 'D': 3}
    return mapping.get(direction, -1)


def update_state_machine():
    """更新狀態機 (每 frame 呼叫)"""
    global current_state, current_direction
    
    w, s, a, d = get_tilt_states()
    centered = is_centered(w, s, a, d)
    active_dir = get_active_direction(w, s, a, d)
    
    if current_state == SystemState.IDLE:
        if active_dir:
            current_state = SystemState.TILTING
            current_direction = active_dir
    
    elif current_state == SystemState.TILTING:
        if centered:
            current_state = SystemState.EXPLORING
    
    elif current_state == SystemState.EXPLORING:
        if active_dir:
            current_state = SystemState.TILTING
            current_direction = active_dir


def onFrameStart(frame):
    update_state_machine()
