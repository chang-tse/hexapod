#pragma once
#include <Arduino.h>

// ===== Servo 通訊 (Mega2560) =====
#define CTRL      Serial2   // 與伺服控制板通訊
#define CTRL_BAUD 9600
#define SERVO_N   18

// ===== Hiwonder/HTD 協議 =====
#define FRAME_HEAD      0x55
#define CMD_SERVO_MOVE  0x03

// ===== 位置限制（0~1000 對應 0°~240°）=====
#define HARD_MIN 0
#define HARD_MAX 1000

// ===== 全域時間參數（此處只宣告，定義在 motion.ino）=====
extern uint16_t moveTime;         // 每幀間隔 (ms)
extern uint16_t transitionDelay;  // 切換方向小延遲 (ms)
extern uint16_t returnTime;
extern uint16_t transTime;         // 回到中姿勢時間 (ms)
extern bool trackEnabled;

// ===== 共用函式宣告（定義在 cpg.ino）=====
uint16_t degToPos(float deg);
void sendMoveAll(uint16_t P[19], uint16_t time_ms);
int currentStep = 0;
const int totalSteps = 20;  // 你的腳本總步數
// ===== CPG 對外介面（定義在 cpg.ino）=====
void initCPG();
void updateCPG();
void setForward();
void setBackward();
void setTurnLeft();
void setTurnRight();
void smoothStop();
void stopTrack();
extern bool motionEnabled;

// ===== 姿勢與變形 =====
void standPose(uint16_t P[19]);
void highPose(uint16_t P[19]);
void walkReadyPose(uint16_t P[19]);
void transformHexapod();
AF_DCMotor motor1(1);
AF_DCMotor motor2(2);
AF_DCMotor motor3(3);
AF_DCMotor motor4(4);
