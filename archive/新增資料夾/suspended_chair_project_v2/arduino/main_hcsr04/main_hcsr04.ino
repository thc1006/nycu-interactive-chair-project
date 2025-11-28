/*
 * ============================================================
 * 懸浮椅體感互動音樂系統 - Arduino 主程式
 * HC-SR04 超音波感測器版本
 * ============================================================
 * 
 * 硬體需求:
 * - Arduino UNO
 * - 4x 水銀開關 (傾斜偵測)
 * - 6x HC-SR04 超音波距離感測器
 * - 4x 10kΩ 電阻 (下拉電阻)
 * 
 * 接線說明:
 * - D2: 水銀開關 W (前傾) + 10kΩ 下拉電阻
 * - D3: 水銀開關 S (後傾) + 10kΩ 下拉電阻
 * - D4: 水銀開關 A (左傾) + 10kΩ 下拉電阻
 * - D5: 水銀開關 D (右傾) + 10kΩ 下拉電阻
 * - D6: 共用 TRIGGER (所有 HC-SR04)
 * - D7-D12: ECHO #1-#6
 * 
 * 輸出格式 (Serial 115200 baud):
 * W:0,S:0,A:0,D:0,D1:45,D2:67,D3:89,D4:34,D5:56,D6:78\n
 * 
 * 作者: Claude Code Assistant
 * 日期: 2025-11-26
 * 版本: 2.0
 * ============================================================
 */

// ==================== 引腳定義 ====================

// 水銀開關 (數位輸入，需外部下拉電阻)
const int PIN_TILT_W = 2;  // 前傾 (Forward)
const int PIN_TILT_S = 3;  // 後傾 (Backward)
const int PIN_TILT_A = 4;  // 左傾 (Left)
const int PIN_TILT_D = 5;  // 右傾 (Right)

// HC-SR04 超音波感測器
const int PIN_TRIGGER = 6;  // 共用 Trigger (輸出)

// Echo 引腳 (輸入)
const int PIN_ECHO_1 = 7;
const int PIN_ECHO_2 = 8;
const int PIN_ECHO_3 = 9;
const int PIN_ECHO_4 = 10;
const int PIN_ECHO_5 = 11;
const int PIN_ECHO_6 = 12;

// Echo 引腳陣列 (方便迴圈處理)
const int ECHO_PINS[6] = {
  PIN_ECHO_1, PIN_ECHO_2, PIN_ECHO_3,
  PIN_ECHO_4, PIN_ECHO_5, PIN_ECHO_6
};

// 狀態 LED (可選)
const int PIN_LED = 13;

// ==================== 設定參數 ====================

// Serial 通訊
const long BAUD_RATE = 115200;

// 更新頻率
const int UPDATE_INTERVAL = 100;  // 100ms = 10Hz

// 消抖時間 (毫秒)
const int DEBOUNCE_TIME = 50;

// 移動平均濾波 - 窗口大小
const int FILTER_SIZE = 3;

// 超音波參數
const unsigned long ULTRASONIC_TIMEOUT = 30000;  // 微秒 (約 5m 超時)
const float SOUND_SPEED = 0.0343;  // cm/μs (聲速)
const float DIST_MIN = 2.0;    // 最小偵測距離 (cm)
const float DIST_MAX = 100.0;  // 最大偵測距離 (cm)

// ==================== 全域變數 ====================

// 水銀開關狀態 (消抖後)
int tiltState[4] = {0, 0, 0, 0};  // W, S, A, D

// 消抖用變數
unsigned long lastDebounceTime[4] = {0, 0, 0, 0};
int lastReading[4] = {LOW, LOW, LOW, LOW};

// 傾斜引腳陣列
const int TILT_PINS[4] = {PIN_TILT_W, PIN_TILT_S, PIN_TILT_A, PIN_TILT_D};

// 距離感測器讀數 (濾波後)
float distance[6] = {100, 100, 100, 100, 100, 100};

// 移動平均濾波緩衝區
float filterBuffer[6][FILTER_SIZE];
int filterIndex[6] = {0, 0, 0, 0, 0, 0};
bool filterInitialized = false;

// 當前測量的感測器索引 (輪流測量)
int currentSensor = 0;

// 時間追蹤
unsigned long lastUpdateTime = 0;
unsigned long lastSensorTime = 0;

// ==================== 函數宣告 ====================

void initPins();
void initFilter();
void readTiltSwitches();
int debounceRead(int index);
float measureDistance(int echoPin);
void updateFilter(int sensorIndex, float newValue);
float getFilteredValue(int sensorIndex);
void sendSerialData();

// ==================== 主程式 ====================

void setup() {
  // 初始化 Serial
  Serial.begin(BAUD_RATE);
  
  // 初始化引腳
  initPins();
  
  // 初始化濾波器
  initFilter();
  
  // 等待穩定
  delay(100);
  
  // 啟動訊息
  Serial.println("# Suspended Chair System v2.0 Initialized");
  Serial.println("# Hardware: Arduino UNO + 4x Tilt Switch + 6x HC-SR04");
  Serial.println("# Format: W:x,S:x,A:x,D:x,D1:xx,D2:xx,D3:xx,D4:xx,D5:xx,D6:xx");
  Serial.println("# Ready!");
}

void loop() {
  unsigned long currentTime = millis();
  
  // 持續更新水銀開關狀態 (含消抖)
  readTiltSwitches();
  
  // 輪流測量超音波感測器 (避免干擾)
  // 每個感測器測量間隔約 15ms
  if (currentTime - lastSensorTime >= 15) {
    lastSensorTime = currentTime;
    
    // 測量當前感測器
    float rawDist = measureDistance(ECHO_PINS[currentSensor]);
    updateFilter(currentSensor, rawDist);
    distance[currentSensor] = getFilteredValue(currentSensor);
    
    // 切換到下一個感測器
    currentSensor = (currentSensor + 1) % 6;
  }
  
  // 固定頻率發送數據
  if (currentTime - lastUpdateTime >= UPDATE_INTERVAL) {
    lastUpdateTime = currentTime;
    sendSerialData();
    
    // 閃爍 LED 表示正常運作
    digitalWrite(PIN_LED, !digitalRead(PIN_LED));
  }
}

// ==================== 函數實作 ====================

/**
 * 初始化引腳
 */
void initPins() {
  // 水銀開關設為輸入 (外部下拉電阻)
  for (int i = 0; i < 4; i++) {
    pinMode(TILT_PINS[i], INPUT);
  }
  
  // 超音波 Trigger 設為輸出
  pinMode(PIN_TRIGGER, OUTPUT);
  digitalWrite(PIN_TRIGGER, LOW);
  
  // 超音波 Echo 設為輸入
  for (int i = 0; i < 6; i++) {
    pinMode(ECHO_PINS[i], INPUT);
  }
  
  // LED 設為輸出
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
}

/**
 * 初始化移動平均濾波器
 */
void initFilter() {
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < FILTER_SIZE; j++) {
      filterBuffer[i][j] = DIST_MAX;  // 初始化為最大距離
    }
    filterIndex[i] = 0;
  }
  filterInitialized = true;
}

/**
 * 讀取所有水銀開關 (含消抖)
 */
void readTiltSwitches() {
  for (int i = 0; i < 4; i++) {
    debounceRead(i);
  }
}

/**
 * 消抖讀取單一水銀開關
 * @param index 開關索引 (0-3)
 * @return 消抖後的狀態
 */
int debounceRead(int index) {
  int reading = digitalRead(TILT_PINS[index]);
  
  // 如果讀數改變，重置消抖計時器
  if (reading != lastReading[index]) {
    lastDebounceTime[index] = millis();
  }
  
  // 如果穩定超過消抖時間，更新狀態
  if ((millis() - lastDebounceTime[index]) > DEBOUNCE_TIME) {
    if (reading != tiltState[index]) {
      tiltState[index] = reading;
    }
  }
  
  lastReading[index] = reading;
  return tiltState[index];
}

/**
 * 測量單一 HC-SR04 距離
 * @param echoPin Echo 引腳
 * @return 距離 (cm)
 */
float measureDistance(int echoPin) {
  // 確保 Trigger 是 LOW
  digitalWrite(PIN_TRIGGER, LOW);
  delayMicroseconds(2);
  
  // 發送 10μs 觸發脈衝
  digitalWrite(PIN_TRIGGER, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIGGER, LOW);
  
  // 測量 Echo 脈衝寬度 (微秒)
  unsigned long duration = pulseIn(echoPin, HIGH, ULTRASONIC_TIMEOUT);
  
  // 如果超時，返回最大距離
  if (duration == 0) {
    return DIST_MAX;
  }
  
  // 計算距離 (來回除以2)
  float dist = (duration * SOUND_SPEED) / 2.0;
  
  // 限制在有效範圍內
  if (dist < DIST_MIN) dist = DIST_MIN;
  if (dist > DIST_MAX) dist = DIST_MAX;
  
  return dist;
}

/**
 * 更新移動平均濾波器
 * @param sensorIndex 感測器索引 (0-5)
 * @param newValue 新測量值
 */
void updateFilter(int sensorIndex, float newValue) {
  filterBuffer[sensorIndex][filterIndex[sensorIndex]] = newValue;
  filterIndex[sensorIndex] = (filterIndex[sensorIndex] + 1) % FILTER_SIZE;
}

/**
 * 取得濾波後的值 (移動平均)
 * @param sensorIndex 感測器索引 (0-5)
 * @return 平均值
 */
float getFilteredValue(int sensorIndex) {
  float sum = 0;
  for (int i = 0; i < FILTER_SIZE; i++) {
    sum += filterBuffer[sensorIndex][i];
  }
  return sum / FILTER_SIZE;
}

/**
 * 發送數據到 Serial (TouchDesigner)
 * 格式: W:0,S:0,A:0,D:0,D1:45,D2:67,D3:89,D4:34,D5:56,D6:78\n
 */
void sendSerialData() {
  // 水銀開關狀態
  Serial.print("W:");
  Serial.print(tiltState[0]);
  Serial.print(",S:");
  Serial.print(tiltState[1]);
  Serial.print(",A:");
  Serial.print(tiltState[2]);
  Serial.print(",D:");
  Serial.print(tiltState[3]);
  
  // 距離感測器數值 (取整數)
  Serial.print(",D1:");
  Serial.print((int)distance[0]);
  Serial.print(",D2:");
  Serial.print((int)distance[1]);
  Serial.print(",D3:");
  Serial.print((int)distance[2]);
  Serial.print(",D4:");
  Serial.print((int)distance[3]);
  Serial.print(",D5:");
  Serial.print((int)distance[4]);
  Serial.print(",D6:");
  Serial.println((int)distance[5]);  // println 會加上 \n
}
