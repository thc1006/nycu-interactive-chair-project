/*
 * ============================================================
 * 水銀開關測試程式
 * ============================================================
 * 
 * 用途: 測試水銀開關接線是否正確
 * 
 * 接線:
 * - D2: 水銀開關 W (前) + 10kΩ 下拉電阻到 GND，另一腳接 5V
 * - D3: 水銀開關 S (後) + 10kΩ 下拉電阻到 GND，另一腳接 5V
 * - D4: 水銀開關 A (左) + 10kΩ 下拉電阻到 GND，另一腳接 5V
 * - D5: 水銀開關 D (右) + 10kΩ 下拉電阻到 GND，另一腳接 5V
 * 
 * 測試方式:
 * 1. 上傳此程式
 * 2. 打開 Serial Monitor (115200 baud)
 * 3. 傾斜 Arduino 板或水銀開關，觀察數值變化
 * 4. 預期: 傾斜時對應方向顯示 1，水平時顯示 0
 * 
 * 日期: 2025-11-26
 * ============================================================
 */

// 引腳定義
const int PIN_TILT_W = 2;  // 前傾
const int PIN_TILT_S = 3;  // 後傾
const int PIN_TILT_A = 4;  // 左傾
const int PIN_TILT_D = 5;  // 右傾

// 用於顯示的名稱
const char* NAMES[] = {"W(前)", "S(後)", "A(左)", "D(右)"};
const int PINS[] = {PIN_TILT_W, PIN_TILT_S, PIN_TILT_A, PIN_TILT_D};

void setup() {
  Serial.begin(115200);
  
  // 設定為輸入
  for (int i = 0; i < 4; i++) {
    pinMode(PINS[i], INPUT);
  }
  
  Serial.println("========================================");
  Serial.println("       水銀開關 (Tilt Switch) 測試      ");
  Serial.println("========================================");
  Serial.println("");
  Serial.println("接線說明:");
  Serial.println("  D2 -> 水銀開關 W -> 5V");
  Serial.println("  D2 -> 10kΩ -> GND");
  Serial.println("  (D3-D5 同上)");
  Serial.println("");
  Serial.println("預期結果:");
  Serial.println("  水平放置: 0");
  Serial.println("  傾斜觸發: 1");
  Serial.println("");
  Serial.println("開始測試...");
  Serial.println("========================================");
}

void loop() {
  // 讀取所有開關
  int w = digitalRead(PIN_TILT_W);
  int s = digitalRead(PIN_TILT_S);
  int a = digitalRead(PIN_TILT_A);
  int d = digitalRead(PIN_TILT_D);
  
  // 顯示狀態
  Serial.print("W:");
  Serial.print(w);
  Serial.print(" | S:");
  Serial.print(s);
  Serial.print(" | A:");
  Serial.print(a);
  Serial.print(" | D:");
  Serial.print(d);
  
  // 顯示哪個方向被觸發
  Serial.print("  ->  ");
  if (w) Serial.print("[前傾] ");
  if (s) Serial.print("[後傾] ");
  if (a) Serial.print("[左傾] ");
  if (d) Serial.print("[右傾] ");
  if (!w && !s && !a && !d) Serial.print("[水平]");
  
  Serial.println();
  
  delay(200);
}
