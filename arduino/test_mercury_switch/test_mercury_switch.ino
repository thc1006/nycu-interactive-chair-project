/*
 * ============================================================================
 * 5108 水銀開關 2A 測試程式
 * ============================================================================
 * 
 * 用途：測試 4 顆水銀開關是否正常運作
 * 
 * 接線：
 *   - D2: 水銀開關 D (右傾) + 10kΩ 下拉電阻
 *   - D3: 水銀開關 A (左傾) + 10kΩ 下拉電阻
 *   - D4: 水銀開關 S (後傾) + 10kΩ 下拉電阻
 *   - D5: 水銀開關 W (前傾) + 10kΩ 下拉電阻
 * 
 * 測試方法：
 *   1. 上傳程式後打開 Serial Monitor (115200 baud)
 *   2. 傾斜水銀開關，觀察對應的輸出變化
 *   3. 正常情況：水平=0, 傾斜=1
 * 
 * ============================================================================
 */

// 引腳定義
const int PIN_TILT_W = 5;   // 前傾
const int PIN_TILT_S = 4;   // 後傾
const int PIN_TILT_A = 3;   // 左傾
const int PIN_TILT_D = 2;   // 右傾

// 消抖參數
const unsigned long DEBOUNCE_TIME = 50;
unsigned long lastChange[4] = {0};
int lastState[4] = {LOW};
int currentState[4] = {LOW};

void setup() {
    Serial.begin(115200);
    
    pinMode(PIN_TILT_W, INPUT);
    pinMode(PIN_TILT_S, INPUT);
    pinMode(PIN_TILT_A, INPUT);
    pinMode(PIN_TILT_D, INPUT);
    
    // 板載 LED 用於視覺回饋
    pinMode(LED_BUILTIN, OUTPUT);
    
    Serial.println("=================================");
    Serial.println("  5108 水銀開關測試程式");
    Serial.println("=================================");
    Serial.println("傾斜開關，觀察數值變化：");
    Serial.println("  W = 前傾 (Forward)");
    Serial.println("  S = 後傾 (Backward)");
    Serial.println("  A = 左傾 (Left)");
    Serial.println("  D = 右傾 (Right)");
    Serial.println("---------------------------------");
    Serial.println("數值: 0=水平, 1=傾斜");
    Serial.println("=================================\n");
    
    delay(1000);
}

void loop() {
    unsigned long currentTime = millis();
    int pins[] = {PIN_TILT_W, PIN_TILT_S, PIN_TILT_A, PIN_TILT_D};
    char labels[] = {'W', 'S', 'A', 'D'};
    
    bool anyActive = false;
    
    // 讀取並消抖
    for (int i = 0; i < 4; i++) {
        int reading = digitalRead(pins[i]);
        
        if (reading != lastState[i]) {
            lastChange[i] = currentTime;
        }
        
        if ((currentTime - lastChange[i]) >= DEBOUNCE_TIME) {
            currentState[i] = reading;
        }
        
        lastState[i] = reading;
        
        if (currentState[i] == HIGH) {
            anyActive = true;
        }
    }
    
    // LED 回饋
    digitalWrite(LED_BUILTIN, anyActive ? HIGH : LOW);
    
    // 輸出狀態
    Serial.print("W:");
    Serial.print(currentState[0]);
    Serial.print(" | S:");
    Serial.print(currentState[1]);
    Serial.print(" | A:");
    Serial.print(currentState[2]);
    Serial.print(" | D:");
    Serial.print(currentState[3]);
    
    // 顯示方向
    Serial.print("  →  ");
    if (currentState[0]) Serial.print("[前傾] ");
    if (currentState[1]) Serial.print("[後傾] ");
    if (currentState[2]) Serial.print("[左傾] ");
    if (currentState[3]) Serial.print("[右傾] ");
    if (!anyActive) Serial.print("[水平]");
    
    Serial.println();
    
    delay(200);
}
