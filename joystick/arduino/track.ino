#include <AFMotor.h>
#include "config.h"
#include <AFMotor.h>  // 確保有這個
extern AF_DCMotor motor1;
extern AF_DCMotor motor2;
extern AF_DCMotor motor3;
extern AF_DCMotor motor4;


// === 馬達設定 ===
AF_DCMotor m1(1), m2(2), m3(3), m4(4);

// 馬達極性 (根據實際方向微調)
const int POL_M1 = +1;
const int POL_M2 = +1;
const int POL_M3 = -1;
const int POL_M4 = -1;

// === 全速模式 ===
const int MAX_SPEED = 255;

// === 當前履帶狀態 ===
bool trackEnabled = false;

// === 馬達控制工具 ===
void setMotor(AF_DCMotor &m, int spd, int pol) {
  long s = (long)spd * pol;
  int mag = abs(s);
  if (mag > 255) mag = 255;
  if (s > 0)      { m.setSpeed(mag); m.run(FORWARD);  }
  else if (s < 0) { m.setSpeed(mag); m.run(BACKWARD); }
  else            { m.run(RELEASE); }
}

void driveTank(int left, int right) {
  setMotor(m1, left, POL_M1);
  setMotor(m2, left, POL_M2);
  setMotor(m3, right, POL_M3);
  setMotor(m4, right, POL_M4);
}

// === 履帶控制指令 ===
void setTrackForward() {
  driveTank(MAX_SPEED, MAX_SPEED);
  trackEnabled = true;
}

void setTrackBackward() {
  driveTank(-MAX_SPEED, -MAX_SPEED);
  trackEnabled = true;
}

void setTrackTurnLeft() {
  driveTank(MAX_SPEED, -MAX_SPEED);
  trackEnabled = true;
}

void setTrackTurnRight() {
  driveTank(-MAX_SPEED, MAX_SPEED);
  trackEnabled = true;
}

void stopTrack() {
  driveTank(0, 0);
  trackEnabled = false;
}

void stopTrackMotors() {
  motor2.setSpeed(0);
  motor4.setSpeed(0);
  motor2.run(RELEASE);
  motor4.run(RELEASE);
  motor1.setSpeed(0);
  motor3.setSpeed(0);
  motor1.run(RELEASE);
  motor3.run(RELEASE);
}



