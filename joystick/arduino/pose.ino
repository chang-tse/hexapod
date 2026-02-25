#include "config.h"

// === 基本站立姿態 ===
void standPose(uint16_t P[19]) {
  
  for (int i = 0; i < 19; i++) P[i] = degToPos(120);

  P[1] = degToPos(120);
  P[3] = degToPos(120);   // 膝拉高
  P[5] = degToPos(120);

  P[2] = degToPos(120);
  P[4] = degToPos(120);
  P[6] = degToPos(120);

  P[7] = degToPos(120);
  P[9] = degToPos(120);
  P[11] = degToPos(120);

  P[8] = degToPos(120);
  P[10] = degToPos(120);
  P[12] = degToPos(120);

  P[13] = degToPos(120);
  P[15] = degToPos(120);
  P[17] = degToPos(120);

  P[14] = degToPos(120);
  P[16] = degToPos(120);
  P[18] = degToPos(120);
  
  sendMoveAll(P, transTime);
  Serial.println("✅highPose ");

}

// === 高姿態 ===
void highPose(uint16_t P[19]) {
  for (int i = 0; i < 19; i++) P[i] = degToPos(120);

  P[1] = degToPos(80);
  P[3] = degToPos(220);   // 膝拉高
  P[5] = degToPos(30);

  P[2] = degToPos(160);
  P[4] = degToPos(220);
  P[6] = degToPos(30);

  P[7] = degToPos(160);
  P[9] = degToPos(220);
  P[11] = degToPos(30);

  P[8] = degToPos(80);
  P[10] = degToPos(220);
  P[12] = degToPos(30);

  P[13] = degToPos(120);
  P[15] = degToPos(220);
  P[17] = degToPos(30);

  P[14] = degToPos(120);
  P[16] = degToPos(180);
  P[18] = degToPos(50);
  
  sendMoveAll(P, transTime);
  Serial.println("✅highPose ");
}

// === 步行準備姿態 ===
void walkReadyPose(uint16_t P[19]) {
  for (int i = 0; i < 19; i++) P[i] = degToPos(120);

  P[1] = degToPos(150);
  P[3] = degToPos(70);
  P[5] = degToPos(190);

  P[2] = degToPos(85);
  P[4] = degToPos(70);
  P[6] = degToPos(190);

  P[7] = degToPos(80);
  P[9] = degToPos(70);
  P[11] = degToPos(190);

  P[8] = degToPos(150);
  P[10] = degToPos(70);
  P[12] = degToPos(190);

  P[13] = degToPos(120);
  P[15] = degToPos(85);
  P[17] = degToPos(195);

  P[14] = degToPos(120);
  P[16] = degToPos(85);
  P[18] = degToPos(200);
  sendMoveAll(P, transTime);
  Serial.println("✅walkReadyPose ");
}
