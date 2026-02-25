void runStep(int step) {
  uint16_t P[19];
  walkReadyPose(P);

  Serial.print("▶️ 執行 Step ");
  Serial.println(step);

  switch (step) {
    case 1:
      Serial.println("▶️ Step 1: 抬起前腳");
      P[1] = degToPos(150);
      P[3] = degToPos(70);
      P[5] = degToPos(180);

      P[2] = degToPos(85);
      P[4] = degToPos(70);
      P[6] = degToPos(180);

      P[7] = degToPos(80);
      P[9] = degToPos(70);
      P[11] = degToPos(190);

      P[8] = degToPos(150);
      P[10] = degToPos(70);
      P[12] = degToPos(190);

      P[13] = degToPos(120);
      P[15] = degToPos(75);
      P[17] = degToPos(195);

      P[14] = degToPos(120);
      P[16] = degToPos(90);
      P[18] = degToPos(190);

      break;
    case 2:
      Serial.println("▶️ Step 1: 抬起前腳");
      P[1] = degToPos(150);
      P[3] = degToPos(70);
      P[5] = degToPos(180);

      P[2] = degToPos(85);
      P[4] = degToPos(70);
      P[6] = degToPos(180);

      P[7] = degToPos(160);
      P[9] = degToPos(70);
      P[11] = degToPos(180);

      P[8] = degToPos(80);
      P[10] = degToPos(70);
      P[12] = degToPos(190);

      P[13] = degToPos(120);
      P[15] = degToPos(75);
      P[17] = degToPos(195);

      P[14] = degToPos(120);
      P[16] = degToPos(90);
      P[18] = degToPos(190);

      break;
    case 3:
      Serial.println("▶️ Step 1: 抬起前腳");
      P[1] = degToPos(150);
      P[3] = degToPos(220);
      P[5] = degToPos(30);

      P[2] = degToPos(85);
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
      P[16] = degToPos(200);
      P[18] = degToPos(30);
      break;
    case 4:
      P[1] = degToPos(150);
      P[3] = degToPos(220);
      P[5] = degToPos(30);

      P[2] = degToPos(85);
      P[4] = degToPos(220);
      P[6] = degToPos(30);

      P[7] = degToPos(160);
      P[9] = degToPos(220);
      P[11] = degToPos(30);

      P[8] = degToPos(80);
      P[10] = degToPos(220);
      P[12] = degToPos(30);

      P[13] = degToPos(90);
      P[15] = degToPos(120);
      P[17] = degToPos(120);

      P[14] = degToPos(150);
      P[16] = degToPos(120);
      P[18] = degToPos(120);
      break;
    case 5:
      P[1] = degToPos(150);
      P[3] = degToPos(220);
      P[5] = degToPos(30);

      P[2] = degToPos(85);
      P[4] = degToPos(220);
      P[6] = degToPos(30);

      P[7] = degToPos(160);
      P[9] = degToPos(220);
      P[11] = degToPos(30);

      P[8] = degToPos(80);
      P[10] = degToPos(220);
      P[12] = degToPos(30);

      P[13] = degToPos(90);
      P[15] = degToPos(220);
      P[17] = degToPos(30);

      P[14] = degToPos(150);
      P[16] = degToPos(200);
      P[18] = degToPos(30);
      break;
    case 6:
      P[1] = degToPos(150);
      P[3] = degToPos(90);
      P[5] = degToPos(30);

      P[2] = degToPos(85);
      P[4] = degToPos(90);
      P[6] = degToPos(30);

      P[7] = degToPos(160);
      P[9] = degToPos(220);
      P[11] = degToPos(30);

      P[8] = degToPos(80);
      P[10] = degToPos(220);
      P[12] = degToPos(30);

      P[13] = degToPos(90);
      P[15] = degToPos(220);
      P[17] = degToPos(30);

      P[14] = degToPos(150);
      P[16] = degToPos(200);
      P[18] = degToPos(30);
      break;
    case 7:
      P[1] = degToPos(80);
      P[3] = degToPos(90);
      P[5] = degToPos(30);

      P[2] = degToPos(160);
      P[4] = degToPos(90);
      P[6] = degToPos(30);

      P[7] = degToPos(160);
      P[9] = degToPos(220);
      P[11] = degToPos(30);

      P[8] = degToPos(80);
      P[10] = degToPos(220);
      P[12] = degToPos(30);

      P[13] = degToPos(90);
      P[15] = degToPos(220);
      P[17] = degToPos(30);

      P[14] = degToPos(150);
      P[16] = degToPos(200);
      P[18] = degToPos(30);
      break;
    case 8:
      P[1] = degToPos(80);
      P[3] = degToPos(180);
      P[5] = degToPos(150);

      P[2] = degToPos(160);
      P[4] = degToPos(180);
      P[6] = degToPos(150);

      P[7] = degToPos(160);
      P[9] = degToPos(220);
      P[11] = degToPos(30);

      P[8] = degToPos(80);
      P[10] = degToPos(220);
      P[12] = degToPos(30);

      P[13] = degToPos(160);
      P[15] = degToPos(220);
      P[17] = degToPos(30);

      P[14] = degToPos(80);
      P[16] = degToPos(200);
      P[18] = degToPos(30);
      break;
    case 9:
      P[1] = degToPos(80);
      P[3] = degToPos(180);
      P[5] = degToPos(150);

      P[2] = degToPos(160);
      P[4] = degToPos(180);
      P[6] = degToPos(150);

      P[7] = degToPos(160);
      P[9] = degToPos(220);
      P[11] = degToPos(30);

      P[8] = degToPos(80);
      P[10] = degToPos(220);
      P[12] = degToPos(30);

      P[13] = degToPos(170);
      P[15] = degToPos(10);
      P[17] = degToPos(100);

      P[14] = degToPos(80);
      P[16] = degToPos(20);
      P[18] = degToPos(100);
      break;
    case 10:
      P[1] = degToPos(80);
      P[3] = degToPos(180);
      P[5] = degToPos(150);

      P[2] = degToPos(160);
      P[4] = degToPos(180);
      P[6] = degToPos(150);

      P[7] = degToPos(160);
      P[9] = degToPos(220);
      P[11] = degToPos(30);

      P[8] = degToPos(80);
      P[10] = degToPos(220);
      P[12] = degToPos(30);

      P[13] = degToPos(180);
      P[15] = degToPos(30);
      P[17] = degToPos(190);

      P[14] = degToPos(70);
      P[16] = degToPos(30);
      P[18] = degToPos(190);
      
      break;
    case 11:
      P[1] = degToPos(80);
      P[3] = degToPos(180);
      P[5] = degToPos(150);

      P[2] = degToPos(160);
      P[4] = degToPos(180);
      P[6] = degToPos(150);

      P[7] = degToPos(160);
      P[9] = degToPos(220);
      P[11] = degToPos(30);

      P[8] = degToPos(80);
      P[10] = degToPos(220);
      P[12] = degToPos(30);

      P[13] = degToPos(170);
      P[15] = degToPos(160);
      P[17] = degToPos(130);

      P[14] = degToPos(80);
      P[16] = degToPos(160);
      P[18] = degToPos(130); 
      break;
    case 12:
      P[1] = degToPos(80);
      P[3] = degToPos(180);
      P[5] = degToPos(150);

      P[2] = degToPos(160);
      P[4] = degToPos(180);
      P[6] = degToPos(150);

      P[7] = degToPos(160);
      P[9] = degToPos(70);
      P[11] = degToPos(190);

      P[8] = degToPos(80);
      P[10] = degToPos(70);
      P[12] = degToPos(190);

      P[13] = degToPos(170);
      P[15] = degToPos(160);
      P[17] = degToPos(130);

      P[14] = degToPos(80);
      P[16] = degToPos(160);
      P[18] = degToPos(130); 
      break;
    case 13:
      P[1] = degToPos(80);
      P[3] = degToPos(180);
      P[5] = degToPos(150);

      P[2] = degToPos(160);
      P[4] = degToPos(180);
      P[6] = degToPos(150);

      P[7] = degToPos(160);
      P[9] = degToPos(200);
      P[11] = degToPos(140);

      P[8] = degToPos(80);
      P[10] = degToPos(200);
      P[12] = degToPos(140);

      P[13] = degToPos(170);
      P[15] = degToPos(160);
      P[17] = degToPos(130);

      P[14] = degToPos(80);
      P[16] = degToPos(160);
      P[18] = degToPos(130); 
      break;
    case 14:
      P[1] = degToPos(80);
      P[3] = degToPos(180);
      P[5] = degToPos(150);

      P[2] = degToPos(160);
      P[4] = degToPos(180);
      P[6] = degToPos(150);

      P[7] = degToPos(160);
      P[9] = degToPos(200);
      P[11] = degToPos(140);

      P[8] = degToPos(80);
      P[10] = degToPos(200);
      P[12] = degToPos(140);

      P[13] = degToPos(40);
      P[15] = degToPos(60);
      P[17] = degToPos(140);

      P[14] = degToPos(210);
      P[16] = degToPos(60);
      P[18] = degToPos(140); 
      break;



    // ...
    default:
      Serial.println("✅ 所有步驟完成");
      currentStep = totalSteps;
      return;
  }

  sendMoveAll(P, 2000);  // 移動速度可調
  delay(800);
  Serial.print("ACTION_DONE STEP ");
  Serial.println(step);
}
void showStepInfo() {
  if (currentStep == 0) {
    Serial.println("[STEP_INFO] Step 0 / 未開始");
  } else {
    Serial.print("[STEP_INFO] Step ");
    Serial.print(currentStep);
    Serial.print(" / ");
    Serial.print(totalSteps);
    Serial.println(" 正在執行...");
  }
}


