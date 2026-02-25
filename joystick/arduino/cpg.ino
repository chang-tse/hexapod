#include "config.h"

// ===== 基本工具 =====
uint16_t degToPos(float deg) {
  if (deg < 0)   deg = 0;
  if (deg > 240) deg = 240;
  return (uint16_t)((long)(deg) * 1000L / 240L);
}

void sendMoveAll(uint16_t P[19], uint16_t time_ms) {
  const uint8_t len = 5 + SERVO_N * 3;
  uint8_t buf[70];
  buf[0] = FRAME_HEAD;
  buf[1] = FRAME_HEAD;
  buf[2] = len;
  buf[3] = CMD_SERVO_MOVE;
  buf[4] = SERVO_N;
  buf[5] = time_ms & 0xFF;
  buf[6] = (time_ms >> 8) & 0xFF;
  int idx = 7;
  for (uint8_t id = 1; id <= SERVO_N; ++id) {
    uint16_t p = P[id];
    if (p < HARD_MIN) p = HARD_MIN;
    if (p > HARD_MAX) p = HARD_MAX;
    buf[idx++] = id;
    buf[idx++] = p & 0xFF;
    buf[idx++] = (p >> 8);
  }
  CTRL.write(buf, len + 2);
}

bool  motionEnabled = false;  // 對外可見（extern）
float f     = 0.65f;          // 預設步頻 (Hz)
float A_hip = 15.0f;          // 髖關節振幅
float A_knee= 25.0f;          // 膝關節振幅
float A_ankle= 5.0f;          // 踝關節振幅（先 0）
float phase_knee  = PI/2.0f;
float phase_ankle = PI/2.0f;

unsigned long lastUpdate = 0;
unsigned long t0 = 0;

// ===== 馬達 ID 映射（依你提供）=====
// Lf: (左前)  1,3,5
// Rf: (右前)  2,4,6
// Lm: (左中)  13,15,17
// Rm: (右中)  14,16,18
// Lb: (左後)  8,10,12
// Rb: (右後)  7,9,11
struct Leg {
  uint8_t hipID, kneeID, ankleID;
  float baseHip, baseKnee, baseAnkle;
  float phaseOffset; // 相位
  int   hipSign;     // 左右方向（+1 向前，-1 向後）
};

// 以三腳交替（tripod）分組：{LF, RB, RM} 同相；{RF, LB, LM} 相差 PI
Leg legs[6] = {
  // hip,knee,ankle, baseHip, baseKnee, baseAnkle, phase, hipSign
  { 1,  3,  5,   150,      70,       180,    0.0f, +1}, // LF (group A)
  { 2,  4,  6,    85,      70,       180,     PI,  -1}, // RF (group B)
  {13, 15, 17,   120,      75,       195,     PI,  +1}, // LM (group B)
  {14, 16, 18,   120,     90,       190,    0.0f, -1}, // RM (group A)
  { 8, 10, 12,   150,      70,       190,     PI,  -1}, // LB (group B)
  { 7,  9, 11,    80,      70,       190,    0.0f, +1}  // RB (group A)
};

// ===== 方向模式 =====
enum MotionMode { MODE_STOPPED, MODE_FORWARD, MODE_BACKWARD, MODE_TURN_LEFT, MODE_TURN_RIGHT };
MotionMode mode = MODE_STOPPED;


// ===== 對外 API：模式切換 =====
void setForward() {
  f = 0.7f; // 前進稍快
  legs[0].hipSign=+1; legs[1].hipSign=-1;
  legs[2].hipSign=+1; legs[3].hipSign=-1;
  legs[4].hipSign=-1; legs[5].hipSign=+1; // 依 ID 映射修正方向
  mode = MODE_FORWARD;
  t0 = millis();
  delay(transitionDelay);
}
void setBackward() {
  f = 0.60f;
  legs[0].hipSign=-1; legs[1].hipSign=+1;
  legs[2].hipSign=-1; legs[3].hipSign=+1;
  legs[4].hipSign=+1; legs[5].hipSign=-1;
  mode = MODE_BACKWARD;
  t0 = millis();
  delay(transitionDelay);
}
void setTurnLeft() {
  f = 0.55f;
  for (int i=0;i<6;i++) legs[i].hipSign = -1;
  mode = MODE_TURN_LEFT;
  t0 = millis();
  delay(transitionDelay);
}
void setTurnRight() {
  f = 0.55f;
  for (int i=0;i<6;i++) legs[i].hipSign = +1;
  mode = MODE_TURN_RIGHT;
  t0 = millis();
  delay(transitionDelay);
}
void smoothStop() {
  uint16_t P[19];
  walkReadyPose(P);
  sendMoveAll(P, returnTime);
  delay(returnTime);
  motionEnabled = false;
  mode = MODE_STOPPED;
}

// ===== 初始化與更新 =====
void initCPG() {
  t0 = millis();
  lastUpdate = 0;
  motionEnabled = false;
}

void updateCPG() {
  if (!motionEnabled) return;

  unsigned long now = millis();
  if (now - lastUpdate < moveTime) return;
  lastUpdate = now;

  static uint16_t P[19];
  for (int i=0;i<19;i++) P[i]=degToPos(120);

  float t = (now - t0) / 1000.0f;
  float omega = 2.0f * PI * f;

  for (int i=0;i<6;i++) {
    Leg &L = legs[i];
    float hip_deg   = L.baseHip   + L.hipSign * A_hip  * sinf(omega*t + L.phaseOffset);
    float knee_deg  = L.baseKnee  +            A_knee * sinf(omega*t + L.phaseOffset + phase_knee);
    float ankle_deg = L.baseAnkle +            A_ankle* sinf(omega*t + L.phaseOffset + phase_ankle);

    P[L.hipID]   = degToPos(hip_deg);
    P[L.kneeID]  = degToPos(knee_deg);
    P[L.ankleID] = degToPos(ankle_deg);
  }

  sendMoveAll(P, moveTime);
}
