#include <Servo.h>

Servo camServo;
int camPin = 22;       // 控制腳位
int camAngle = 90;     // 當前角度
bool camEnabled = true;

const int DEADZONE = 20;    // 搖桿死區範圍
const int STEP = 3;         // 每次微調量
const int CAM_MIN = 30;     // 可動下限
const int CAM_MAX = 120;    // 可動上限

// === 初始化相機伺服 ===
void initCamera() {
  camServo.attach(camPin);
  camAngle = constrain(90, CAM_MIN, CAM_MAX);
  camServo.write(camAngle);
  Serial.print("[CAM] 相機伺服啟動完成 (歸中 ");
  Serial.print(camAngle);
  Serial.println("°)");
}

// === 搖桿輸入更新相機角度 ===
void updateCameraFromJoystick(int wt) {
  if (!camEnabled) return;

  if (abs(wt) < DEADZONE) return;

  if (wt > DEADZONE) {
    camAngle += STEP;   // 搖桿往上
  } else if (wt < -DEADZONE) {
    camAngle -= STEP;   // 搖桿往下
  }

  // 加入上下限限制
  camAngle = constrain(camAngle, CAM_MIN, CAM_MAX);
  camServo.write(camAngle);

  Serial.print("[CAM] wt=");
  Serial.print(wt);
  Serial.print(" → 角度=");
  Serial.println(camAngle);
}

// === 禁用相機控制 ===
void disableCamera() {
  camEnabled = false;
  Serial.println("[CAM] 控制暫停");
}

// === 啟用相機控制 ===
void enableCamera() {
  camEnabled = true;
  Serial.println("[CAM] 控制啟用");
}
