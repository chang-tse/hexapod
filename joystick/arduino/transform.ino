#include "config.h"

// === 變形流程 ===
// 這個函式會被主程式在接收到 't' 指令時呼叫
// 例如 joystick.py 按下 △ → 傳 "t\r\n" → Arduino 執行 transformHexapod()


void transformHexapod() {
    Serial.println("🦾 [撥開流程] 開始");

  uint16_t P[19];
  walkReadyPose(P);            // 從站立姿態開始
  sendMoveAll(P, 1500);
  delay(1000);

  // === Step 1: 前腳抬起 ===
  Serial.println("⬆️ 抬起前腳");
  P[15] = degToPos(40);   // 
  P[16] = degToPos(40);   // 
  P[13] = degToPos(85);   // 
  P[14] = degToPos(155);   //
  sendMoveAll(P, 2000);
  delay(2000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[15] = degToPos(140);   // 
  P[16] = degToPos(140);   // 
  P[17] = degToPos(160);   // 
  P[18] = degToPos(160);   //
  sendMoveAll(P, 2000);
  delay(2000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[1] = degToPos(75);   // 
  P[3] = degToPos(190);   // 
  P[5] = degToPos(140);   // 
  P[2] = degToPos(160);   // 
  P[4] = degToPos(190);   // 
  P[6] = degToPos(140);   // 
  sendMoveAll(P, 2000);
  delay(2000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[15] = degToPos(40);   // 
  P[16] = degToPos(40);   // 
  P[13] = degToPos(155);   // 
  P[14] = degToPos(85);   //
  sendMoveAll(P, 2000);
  delay(2000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[15] = degToPos(150);   // 
  P[16] = degToPos(150);   // 
  P[17] = degToPos(150);   // 
  P[18] = degToPos(150);   //
  sendMoveAll(P, 2000);
  delay(2000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[8] = degToPos(75);   // 
  P[10] = degToPos(190);   // 
  P[12] = degToPos(150);   // 
  P[7] = degToPos(160);   // 
  P[9] = degToPos(190);   // 
  P[11] = degToPos(150);   // 
  sendMoveAll(P, 2000);
  delay(2000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }

  P[13] = degToPos(40);   // 
  P[15] = degToPos(40);   // 
  P[17] = degToPos(150);   // 
  P[14] = degToPos(200);   // 
  P[16] = degToPos(50);   // 
  P[18] = degToPos(160);   // 
  sendMoveAll(P, 2000);
  delay(2000);
  if (Serial.available() && Serial.peek() == 'x') { Serial.read(); emergencyStop(); return; }



  Serial.println("✅ [變形流程] 完成");
}