
#include <AFMotor.h>
#include "config.h"
#include <Wire.h>
#include <MPU6050_tockn.h>

uint16_t P[19];

// 避免重複處理一樣的搖桿值
int last_wt = 999, last_ws = 999, last_tt = 999, last_ts = 999;

unsigned long lastSerialFlush = 0;
const unsigned long SERIAL_FLUSH_INTERVAL = 5000; // 每 5 秒清一次
const int SERIAL_BUFFER_LIMIT = 400;              // 快滿時清除

// 解析搖桿字串： "M:wt,ws,tt,ts"
void handleJoystickMessage(String line) {
  int values[4] = {0, 0, 0, 0};
  int start = 2; // 跳過 "M:"
  for (int i = 0; i < 4; i++) {
    int comma = line.indexOf(',', start);
    if (comma == -1 && i < 3) return;
    values[i] = line.substring(start, (comma == -1) ? line.length() : comma).toInt();
    start = comma + 1;
  }

  int wt = values[0];
  int ws = values[1];
  int tt = values[2];
  int ts = values[3];
  updateCameraFromJoystick(wt);

  if (abs(tt) < 10 && abs(ts) < 10) {
    stopTrackMotors();
    return;
  }

  // === 僅在變化時更新 ===
  if (wt != last_wt || ws != last_ws || tt != last_tt || ts != last_ts) {
    Serial.print("🎮 Joystick 更新：");
    Serial.print(wt); Serial.print(", ");
    Serial.print(ws); Serial.print(", ");
    Serial.print(tt); Serial.print(", ");
    Serial.println(ts);

    // === 左搖桿控制四個方向 ===
    if (wt > 50) {

    } else if (wt < -50) {
 
    } else if (ws > 50) {

    } else if (ws < -50) {

    } else {
      if (motionEnabled) smoothStop();
      motionEnabled = false;
    }

    if (tt > 50) {
      setTrackForward();
    } else if (tt < -50) {
      setTrackBackward();
    } else if (ts > 50) {
      setTrackTurnRight();
    } else if (ts < -50) {
      setTrackTurnLeft();
    } else {
      if (trackEnabled) stopTrack();
    }

    // 更新上一次的值
    last_wt = wt;
    last_ws = ws;
    last_tt = tt;
    last_ts = ts;
  }
}


void setup() {
  Serial.begin(9600);      // 搖桿/PC 連線
  CTRL.begin(CTRL_BAUD);   // 伺服控制板
  
  Wire.begin();
  delay(500);
  Serial.println("🤖 Hexapod Ready (Mega2560 + HTD-45H)");
  walkReadyPose(P);            // 安全起始
  initCPG();               // 初始化 CPG
  currentStep = 0;
  initCamera();

}

void loop() {

  // 清 USB 串口快滿的資料（避免延遲）
  if (millis() - lastSerialFlush > SERIAL_FLUSH_INTERVAL) {
    while (Serial.available() > SERIAL_BUFFER_LIMIT) Serial.read();
    lastSerialFlush = millis();

  }

  // 接收指令
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (line.length()==0) { updateCPG(); return; }

    if (line == "w") {                // R2 下一步
      currentStep++;
      if (currentStep > totalSteps) {
        currentStep = totalSteps;
        Serial.println("🚩 已到最後一步，無法再前進");
      } else {
        showStepInfo();
        runStep(currentStep);
      }
    }
    else if (line == "q") {           // L2 上一步
      currentStep--;
      if (currentStep < 1) {
        currentStep = 1;
        Serial.println("🔙 已在第一步，無法再返回");
      } else {
        showStepInfo();
        runStep(currentStep);
      }
    }


    if (line == "s") {
      walkReadyPose(P);
      sendMoveAll(P, transTime);
    } else if (line == "h") {
      highPose(P);
      sendMoveAll(P, transTime);
    } else if (line == "t") {
      transformHexapod();
    } else if (line == "P") {
      pushAsideleft();
    } else if (line == "k") {
      pushAsideright();
    } else if (line.startsWith("M:")) {
      handleJoystickMessage(line);
    } else if (line == "x") {
      Serial.println("🛑 [安全停止] 收到 X 指令");
      emergencyStop();
      currentStep = 0;
      
    }else if (line == "F") {
      Serial.println("🚶 前進 CPG 啟動");
      setForward();
      motionEnabled = true;
    }
    else if (line == "B") {
      Serial.println("⬅️ 後退 CPG 啟動");
      setBackward();
      motionEnabled = true;
    }
    else if (line == "L") {
      Serial.println("↩️ 左轉 CPG 啟動");
      setTurnLeft();
      motionEnabled = true;
    }
    else if (line == "R") {
      Serial.println("↪️ 右轉 CPG 啟動");
      setTurnRight();
      motionEnabled = true;
    }

  }

  // 非阻塞更新 CPG
  updateCPG();
}

