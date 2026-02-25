#include "config.h"

// 這三個變數在 config.h 以 extern 宣告，僅此檔案「定義」
uint16_t moveTime        = 60;    // CPG 更新幀時間 (ms)
uint16_t transTime       = 3000;  
uint16_t transitionDelay = 500;   // 方向切換小延遲 (ms)
uint16_t returnTime      = 1500;  // smoothStop() 回中用時 (ms)

void emergencyStop() {
  // 停止 CPG
  motionEnabled = false;
  t0 = millis();          // 🔹 重置 CPG 相位起點
  lastUpdate = 0;         // 🔹 清除上次更新時間

  // 停止履帶
  trackEnabled = false;
  stopTrack();

  // 停止所有伺服動作（保持當前姿勢即可，不回原點）
  Serial.println("🛑 [Emergency] CPG / Track fully stopped.");
}