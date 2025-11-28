/*
 * ============================================================================
 * 懸浮椅體感互動音樂系統 - Arduino 主程式
 * ============================================================================
 * 
 * 硬體配置：
 *   - Arduino UNO R3
 *   - 4 顆 5108 水銀開關 2A (傾斜偵測)
 *   - 6 顆 HC-SR04 超音波感測器 (距離偵測)
 * 
 * 引腳分配：
 *   - D2: 水銀開關 D (右傾)
 *   - D3: 水銀開關 A (左傾)
 *   - D4: 水銀開關 S (後傾)
 *   - D5: 水銀開關 W (前傾)
 *   - D6: HC-SR04 共用 Trigger
 *   - D7-D12: HC-SR04 #1-#6 Echo
 * 
 * Serial 輸出格式：
 *   W:0,S:0,A:0,D:0,D1:45,D2:67,D3:89,D4:34,D5:56,D6:78\n
 * 
 * 作者：Claude AI
 * 版本：2.0
 * 日期：2025-11-26
 * 
 * ============================================================================
 */

// ============================================================================
// 引腳定義
// ============================================================================

// 水銀開關引腳 (數位輸入，配合 10kΩ 下拉電阻)
const int PIN_TILT_W = 5;   // 前傾 (Forward)
const int PIN_TILT_S = 4;   // 後傾 (Backward)
const int PIN_TILT_A = 3;   // 左傾 (Left)
const int PIN_TILT_D = 2;   // 右傾 (Right)

// HC-SR04 超音波感測器引腳
const int PIN_TRIG = 6;     // 共用 Trigger (所有感測器)
const int PIN_ECHO[] = {7, 8, 9, 10, 11, 12};  // Echo 1-6

// 感測器數量
const int NUM_DISTANCE_SENSORS = 6;
const int NUM_TILT_SWITCHES = 4;

// ============================================================================
// 時間參數
// ============================================================================

const unsigned long SERIAL_BAUD = 115200;     // Serial 鮑率
const unsigned long UPDATE_INTERVAL = 100;    // 更新間隔 (ms) - HC-SR04 需要較長間隔
const unsigned long DEBOUNCE_TIME = 50;       // 水銀開關消抖時間 (ms)
const unsigned long ULTRASONIC_TIMEOUT = 30000;  // 超音波超時 (μs) ≈ 500cm

// ============================================================================
// 消抖與濾波參數
// ============================================================================

// 移動平均濾波
const int FILTER_SIZE = 5;
int distanceBuffer[NUM_DISTANCE_SENSORS][FILTER_SIZE];
int bufferIndex[NUM_DISTANCE_SENSORS] = {0};
bool bufferFilled[NUM_DISTANCE_SENSORS] = {false};

// 水銀開關消抖
unsigned long lastTiltChange[NUM_TILT_SWITCHES] = {0};
int lastTiltState[NUM_TILT_SWITCHES] = {LOW};
int currentTiltState[NUM_TILT_SWITCHES] = {LOW};

// 距離感測器數值
int currentDistance[NUM_DISTANCE_SENSORS] = {0};

// 時間追蹤
unsigned long lastUpdateTime = 0;

// ============================================================================
// 初始化
// ============================================================================

void setup() {
    // 初始化 Serial
    Serial.begin(SERIAL_BAUD);
    while (!Serial) {
        ; // 等待 Serial 連接 (Leonardo/Micro 需要)
    }
    
    // 初始化水銀開關引腳 (使用外部下拉電阻)
    pinMode(PIN_TILT_W, INPUT);
    pinMode(PIN_TILT_S, INPUT);
    pinMode(PIN_TILT_A, INPUT);
    pinMode(PIN_TILT_D, INPUT);
    
    // 初始化 HC-SR04 引腳
    pinMode(PIN_TRIG, OUTPUT);
    digitalWrite(PIN_TRIG, LOW);
    
    for (int i = 0; i < NUM_DISTANCE_SENSORS; i++) {
        pinMode(PIN_ECHO[i], INPUT);
    }
    
    // 初始化濾波緩衝區
    for (int i = 0; i < NUM_DISTANCE_SENSORS; i++) {
        for (int j = 0; j < FILTER_SIZE; j++) {
            distanceBuffer[i][j] = 0;
        }
    }
    
    // 啟動訊息
    Serial.println("# Suspended Chair Sensor System v2.0");
    Serial.println("# Hardware: Arduino UNO + HC-SR04 x6 + 5108 Mercury Switch x4");
    Serial.println("# Format: W:x,S:x,A:x,D:x,D1:xx,D2:xx,D3:xx,D4:xx,D5:xx,D6:xx");
    Serial.println("# Ready!");
    
    delay(100);
}

// ============================================================================
// 主迴圈
// ============================================================================

void loop() {
    unsigned long currentTime = millis();
    
    // 持續讀取水銀開關狀態 (高頻率消抖)
    updateTiltSwitches(currentTime);
    
    // 定時更新距離感測器並輸出數據
    if (currentTime - lastUpdateTime >= UPDATE_INTERVAL) {
        lastUpdateTime = currentTime;
        
        // 輪流讀取 HC-SR04 (避免互相干擾)
        updateDistanceSensors();
        
        // 輸出數據
        sendSerialData();
    }
}

// ============================================================================
// 水銀開關讀取 (含消抖)
// ============================================================================

void updateTiltSwitches(unsigned long currentTime) {
    int tiltPins[] = {PIN_TILT_W, PIN_TILT_S, PIN_TILT_A, PIN_TILT_D};
    
    for (int i = 0; i < NUM_TILT_SWITCHES; i++) {
        int reading = digitalRead(tiltPins[i]);
        
        // 狀態變化時重置計時器
        if (reading != lastTiltState[i]) {
            lastTiltChange[i] = currentTime;
        }
        
        // 消抖確認
        if ((currentTime - lastTiltChange[i]) >= DEBOUNCE_TIME) {
            currentTiltState[i] = reading;
        }
        
        lastTiltState[i] = reading;
    }
}

// ============================================================================
// HC-SR04 超音波感測器讀取
// ============================================================================

void updateDistanceSensors() {
    for (int i = 0; i < NUM_DISTANCE_SENSORS; i++) {
        // 測量單一感測器
        int distance = measureDistance(i);
        
        // 應用移動平均濾波
        currentDistance[i] = applyFilter(i, distance);
        
        // 短暫延遲避免干擾
        delayMicroseconds(100);
    }
}

// 測量單一 HC-SR04 的距離
int measureDistance(int sensorIndex) {
    // 發送 10μs 觸發脈衝
    digitalWrite(PIN_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(PIN_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);
    
    // 讀取 Echo 回波時間
    unsigned long duration = pulseIn(PIN_ECHO[sensorIndex], HIGH, ULTRASONIC_TIMEOUT);
    
    // 計算距離 (cm)
    // 聲速 ≈ 343 m/s = 0.0343 cm/μs
    // 距離 = 時間 × 速度 / 2 (來回)
    int distance = 0;
    if (duration > 0) {
        distance = duration * 0.0343 / 2;
        
        // 限制範圍 2-400 cm
        if (distance < 2) distance = 2;
        if (distance > 400) distance = 400;
    }
    
    return distance;
}

// ============================================================================
// 移動平均濾波
// ============================================================================

int applyFilter(int sensorIndex, int newValue) {
    // 將新值加入緩衝區
    distanceBuffer[sensorIndex][bufferIndex[sensorIndex]] = newValue;
    bufferIndex[sensorIndex] = (bufferIndex[sensorIndex] + 1) % FILTER_SIZE;
    
    // 檢查緩衝區是否已填滿
    if (bufferIndex[sensorIndex] == 0) {
        bufferFilled[sensorIndex] = true;
    }
    
    // 計算平均值
    int sum = 0;
    int count = bufferFilled[sensorIndex] ? FILTER_SIZE : bufferIndex[sensorIndex];
    
    if (count == 0) return newValue;
    
    for (int i = 0; i < count; i++) {
        sum += distanceBuffer[sensorIndex][i];
    }
    
    return sum / count;
}

// ============================================================================
// Serial 數據輸出
// ============================================================================

void sendSerialData() {
    // 格式: W:0,S:0,A:0,D:0,D1:45,D2:67,D3:89,D4:34,D5:56,D6:78
    
    Serial.print("W:");
    Serial.print(currentTiltState[0]);  // 前傾
    Serial.print(",S:");
    Serial.print(currentTiltState[1]);  // 後傾
    Serial.print(",A:");
    Serial.print(currentTiltState[2]);  // 左傾
    Serial.print(",D:");
    Serial.print(currentTiltState[3]);  // 右傾
    
    for (int i = 0; i < NUM_DISTANCE_SENSORS; i++) {
        Serial.print(",D");
        Serial.print(i + 1);
        Serial.print(":");
        Serial.print(currentDistance[i]);
    }
    
    Serial.println();  // 換行結束
}

// ============================================================================
// 除錯函數 (可選)
// ============================================================================

#ifdef DEBUG_MODE
void printDebugInfo() {
    Serial.println("=== DEBUG INFO ===");
    
    Serial.print("Tilt States: W=");
    Serial.print(currentTiltState[0]);
    Serial.print(" S=");
    Serial.print(currentTiltState[1]);
    Serial.print(" A=");
    Serial.print(currentTiltState[2]);
    Serial.print(" D=");
    Serial.println(currentTiltState[3]);
    
    Serial.print("Distances: ");
    for (int i = 0; i < NUM_DISTANCE_SENSORS; i++) {
        Serial.print("D");
        Serial.print(i + 1);
        Serial.print("=");
        Serial.print(currentDistance[i]);
        Serial.print("cm ");
    }
    Serial.println();
    
    Serial.println("==================");
}
#endif
