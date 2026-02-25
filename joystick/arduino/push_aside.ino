#include "config.h"

// === 撥開障礙物流程 ===
// 在主程式中接收到 'P' 指令時會呼叫此函式
// 例如：joystick.py 按下 R1 → 傳送 "P\r\n" → Arduino 執行 pushAside()

void pushAsideleft() {
  Serial.println("🦾 [撥開流程] 開始");

  uint16_t P[19];
  walkReadyPose(P);            // 從站立姿態開始
  sendMoveAll(P, 1500);
  delay(1000);

  // === Step 1: 前腳抬起 ===
  Serial.println("⬆️ 抬起前腳");
  P[13] = degToPos(90);   //支撐腳抬起向前
  P[15] = degToPos(40);   // 
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[15] = degToPos(75);   
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[3] = degToPos(40);   // 左前腳抬高
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[1] = degToPos(65);   // 左前腳抬高
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[3] = degToPos(120);   // 伸腳
  P[5] = degToPos(50);
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[1] = degToPos(160);   // 左前腳抬高
  sendMoveAll(P, 1500);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[3] = degToPos(30);   // 左前腳抬高
  P[5] = degToPos(180);
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }


  // === Step 5: 回到站立 ===
  Serial.println("🦿 回到站立姿態");
  walkReadyPose(P);
  sendMoveAll(P, 1500);
  delay(1500);

  Serial.println("✅ [撥開流程] 完成");
  Serial.println("ACTION_DONE");
}
void pushAsideright() {
  Serial.println("🦾 [撥開流程] 開始");

  uint16_t P[19];
  walkReadyPose(P);            // 從站立姿態開始
  sendMoveAll(P, 1500);
  delay(1000);

  // === Step 1: 前腳抬起 ===
  Serial.println("⬆️ 抬起前腳");
  P[14] = degToPos(120);   //支撐腳抬起向前
  P[16] = degToPos(40);   // 
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[14] = degToPos(150);   //支撐腳抬起向前
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }
  
  P[16] = degToPos(90);   //支撐腳抬起向前
  P[18] = degToPos(190);   // 
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[4] = degToPos(40);   //支撐腳抬起向前
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[2] = degToPos(160);   //支撐腳抬起向前
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[4] = degToPos(120);   //支撐腳抬起向前
  P[6] = degToPos(60);   //支撐腳抬起向前
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[2] = degToPos(80);   //支撐腳抬起向前
  sendMoveAll(P, 1000);
  delay(1000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  // === Step 5: 回到站立 ===
  Serial.println("🦿 回到站立姿態");
  walkReadyPose(P);
  sendMoveAll(P, 1500);
  delay(1500);

  Serial.println("✅ [撥開流程] 完成");
  Serial.println("ACTION_DONE");
}
