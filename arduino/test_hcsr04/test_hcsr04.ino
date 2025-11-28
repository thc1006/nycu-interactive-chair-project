/*
 * ============================================================================
 * HC-SR04 超音波感測器測試程式
 * ============================================================================
 * 
 * 用途：測試 6 顆 HC-SR04 超音波感測器是否正常運作
 * 
 * 接線：
 *   - D6:  共用 Trigger (連接所有 HC-SR04 的 Trig)
 *   - D7:  HC-SR04 #1 Echo
 *   - D8:  HC-SR04 #2 Echo
 *   - D9:  HC-SR04 #3 Echo
 *   - D10: HC-SR04 #4 Echo
 *   - D11: HC-SR04 #5 Echo
 *   - D12: HC-SR04 #6 Echo
 *   - VCC: 5V (所有感測器共用)
 *   - GND: GND (所有感測器共用)
 * 
 * 測試方法：
 *   1. 上傳程式後打開 Serial Monitor (115200 baud)
 *   2. 將手掌放在感測器前方，觀察距離變化
 *   3. 正常範圍：2-400cm
 *   4. 如果顯示 0，表示超出範圍或感測器故障
 * 
 * ============================================================================
 */

// 引腳定義
const int PIN_TRIG = 6;
const int PIN_ECHO[] = {7, 8, 9, 10, 11, 12};
const int NUM_SENSORS = 6;

// 超時設定 (μs) - 對應約 500cm
const unsigned long TIMEOUT = 30000;

void setup() {
    Serial.begin(115200);
    
    pinMode(PIN_TRIG, OUTPUT);
    digitalWrite(PIN_TRIG, LOW);
    
    for (int i = 0; i < NUM_SENSORS; i++) {
        pinMode(PIN_ECHO[i], INPUT);
    }
    
    Serial.println("==========================================");
    Serial.println("    HC-SR04 超音波感測器測試程式");
    Serial.println("==========================================");
    Serial.println("測試方法：");
    Serial.println("  1. 將手掌放在感測器前方 10-50cm");
    Serial.println("  2. 觀察距離數值變化");
    Serial.println("  3. 距離 0 = 超出範圍或故障");
    Serial.println("------------------------------------------");
    Serial.println("正常範圍：2-400 cm");
    Serial.println("==========================================\n");
    
    delay(1000);
}

void loop() {
    Serial.println("--- 測量中 ---");
    
    for (int i = 0; i < NUM_SENSORS; i++) {
        int distance = measureDistance(i);
        
        Serial.print("  感測器 #");
        Serial.print(i + 1);
        Serial.print(" (D");
        Serial.print(PIN_ECHO[i]);
        Serial.print("): ");
        
        if (distance > 0) {
            Serial.print(distance);
            Serial.print(" cm");
            
            // 距離條形圖
            Serial.print("  ");
            int bars = distance / 10;
            if (bars > 30) bars = 30;
            for (int j = 0; j < bars; j++) {
                Serial.print("█");
            }
        } else {
            Serial.print("N/A (超出範圍或故障)");
        }
        
        Serial.println();
        
        delay(60);  // 避免感測器互相干擾
    }
    
    Serial.println();
    delay(500);
}

int measureDistance(int sensorIndex) {
    // 發送觸發脈衝
    digitalWrite(PIN_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(PIN_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);
    
    // 讀取回波時間
    unsigned long duration = pulseIn(PIN_ECHO[sensorIndex], HIGH, TIMEOUT);
    
    // 計算距離
    if (duration > 0) {
        int distance = duration * 0.0343 / 2;
        if (distance >= 2 && distance <= 400) {
            return distance;
        }
    }
    
    return 0;
}
