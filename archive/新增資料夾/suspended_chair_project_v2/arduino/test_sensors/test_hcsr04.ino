/*
 * ============================================================
 * HC-SR04 超音波感測器測試程式
 * ============================================================
 * 
 * 用途: 測試 HC-SR04 接線和距離測量
 * 
 * 接線:
 * - D6: 共用 TRIGGER (連接所有 HC-SR04 的 TRIG)
 * - D7: HC-SR04 #1 ECHO
 * - D8: HC-SR04 #2 ECHO
 * - D9: HC-SR04 #3 ECHO
 * - D10: HC-SR04 #4 ECHO
 * - D11: HC-SR04 #5 ECHO
 * - D12: HC-SR04 #6 ECHO
 * - 5V: 所有 HC-SR04 VCC
 * - GND: 所有 HC-SR04 GND
 * 
 * 測試方式:
 * 1. 上傳此程式
 * 2. 打開 Serial Monitor (115200 baud)
 * 3. 將手或物體靠近/遠離感測器
 * 4. 觀察距離數值變化
 * 
 * 日期: 2025-11-26
 * ============================================================
 */

// 引腳定義
const int PIN_TRIGGER = 6;

const int ECHO_PINS[] = {7, 8, 9, 10, 11, 12};
const int NUM_SENSORS = 6;

// 超音波參數
const unsigned long TIMEOUT = 30000;  // 微秒
const float SOUND_SPEED = 0.0343;     // cm/μs

void setup() {
  Serial.begin(115200);
  
  // Trigger 設為輸出
  pinMode(PIN_TRIGGER, OUTPUT);
  digitalWrite(PIN_TRIGGER, LOW);
  
  // Echo 設為輸入
  for (int i = 0; i < NUM_SENSORS; i++) {
    pinMode(ECHO_PINS[i], INPUT);
  }
  
  Serial.println("========================================");
  Serial.println("     HC-SR04 超音波感測器測試           ");
  Serial.println("========================================");
  Serial.println("");
  Serial.println("接線說明:");
  Serial.println("  D6 -> 所有 HC-SR04 TRIG (共用)");
  Serial.println("  D7-D12 -> HC-SR04 #1-#6 ECHO");
  Serial.println("  5V -> 所有 VCC");
  Serial.println("  GND -> 所有 GND");
  Serial.println("");
  Serial.println("開始測試...");
  Serial.println("========================================");
}

void loop() {
  Serial.println("--- 距離讀數 (cm) ---");
  
  // 逐一測量每個感測器
  for (int i = 0; i < NUM_SENSORS; i++) {
    float dist = measureDistance(ECHO_PINS[i]);
    
    Serial.print("Sensor #");
    Serial.print(i + 1);
    Serial.print(" (D");
    Serial.print(ECHO_PINS[i]);
    Serial.print("): ");
    
    if (dist >= 100) {
      Serial.println("OUT OF RANGE");
    } else {
      Serial.print(dist, 1);
      Serial.print(" cm ");
      
      // 視覺化距離條
      int bars = map(constrain((int)dist, 0, 100), 0, 100, 1, 20);
      Serial.print("[");
      for (int j = 0; j < 20; j++) {
        if (j < bars) Serial.print("=");
        else Serial.print(" ");
      }
      Serial.println("]");
    }
    
    delay(50);  // 等待避免干擾
  }
  
  Serial.println("");
  delay(500);
}

/**
 * 測量距離
 */
float measureDistance(int echoPin) {
  // 發送觸發脈衝
  digitalWrite(PIN_TRIGGER, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIGGER, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIGGER, LOW);
  
  // 測量 Echo 脈衝
  unsigned long duration = pulseIn(echoPin, HIGH, TIMEOUT);
  
  if (duration == 0) {
    return 100.0;  // 超時
  }
  
  // 計算距離
  float dist = (duration * SOUND_SPEED) / 2.0;
  
  if (dist < 2) dist = 2;
  if (dist > 100) dist = 100;
  
  return dist;
}
