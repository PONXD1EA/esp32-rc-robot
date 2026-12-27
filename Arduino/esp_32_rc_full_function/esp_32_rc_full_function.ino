/*

Coding by PadriewRoboshop

Date : 16 / 06 / 2026


*/




/*

Mac Address

01 = {0xA0, 0x5A, 0x5F, 0x94, 0xB9, 0xEB} : ang_init = 0; : ang_final = 95; Finish

02 = {0xA0, 0x5A, 0x5F, 0x77, 0x27, 0x3F} : ang_init = 0; : ang_final = 90; Finish

03 = {0xA0, 0x5A, 0x5F, 0x78, 0x40, 0xF8} : ang_init = 0; : ang_final = 95; Finish

04 = {0xA0, 0x5A, 0x5F, 0x96, 0x34, 0x48} : ang_init = 0; : ang_finaln = 97; Finish

05 = {0xA0, 0x5A, 0x5F, 0x77, 0xBD, 0xB8} : ang_init = 0; : ang_final = 90; Finish

19 = {0xA0, 0x5A, 0x5F, 0x81, 0xF3, 0x67} : ang_init = 0; : ang_final = 90; Finish

07 = {0xA0, 0x5A, 0x5F, 0x94, 0xAD, 0x94} : ang_init = 0; : ang_final = 95; Finish

08 = {0xA0, 0x5A, 0x5F, 0x5A, 0xB2, 0xDA} : ang_init = 0; : ang_final = 93; Finish

09 = {0xA0, 0x5A, 0x5F, 0x94, 0xF9, 0xD2} : ang_init = 0; : ang_final = 98; Finish

10 = {0xA0, 0x5A, 0x5F, 0x94, 0xD4, 0x69} : ang_init = 9; : ang_final = 108; Finish 

*/


#include <Bluepad32.h>
#include <ESP32Servo.h>

// ==================== Motor Pins ====================
const int L_IN1 = 19;
const int L_IN2 = 26;
const int R_IN3 = 27;
const int R_IN4 = 33;


// ==================== Servo Pins ====================
const int SV1_PIN = 13;
const int SV2_PIN = 14;
const int SV3_PIN = 23;

// ==================== LEDC Channels ====================
const int CH_L_FWD = 4;
const int CH_L_REV = 5;
const int CH_R_FWD = 6;
const int CH_R_REV = 7;

const int MOTOR_HZ = 2000;
const int MOTOR_BITS = 8;  

// ==================== Tuning ====================
const int DEADZONE = 3;
const int MAX_PWM = 255; //Max Speed
const int MODIFIED_PWM_FB = 160; //Foward Backward Speed Dpad
const int MODIFIED_PWM_Turn = 180; //Turn Speed Dpad

// ==================== Controller Lock ====================

const uint8_t FIXED_ADDR[6] = {0xA0, 0x5A, 0x5F, 0x94, 0xF9, 0xD2};

#define USE_FIXED_ADDR //open to lock mac address

ControllerPtr myControllers[BP32_MAX_GAMEPADS];
Servo s1;

int leftSpeed = 0, rightSpeed = 0;
int ang = 0;
int ang_init = 0 , ang_final = 90; //edit servo position

// ==================== Function ====================

bool addrEqual(const uint8_t* a, const uint8_t* b) {
  for (int i = 0; i < 6; i++)
    if (a[i] != b[i]) return false;
  return true;
}

int applyDeadzone(int val, int dz) {
  if (abs(val) <= dz) return 0;
  return map(abs(val), dz, MAX_PWM, 0, MAX_PWM) * (val > 0 ? 1 : -1);
}

// ==================== Motor Control ====================

void setMotor(int ch_fwd, int ch_rev, int speed) {
  int s = applyDeadzone(speed, DEADZONE);

  if (s > 0) {
    ledcWrite(ch_rev, 0);
    ledcWrite(ch_fwd, s);
  } else if (s < 0) {
    ledcWrite(ch_fwd, 0);
    ledcWrite(ch_rev, -s);
  } else {
    ledcWrite(ch_fwd, MAX_PWM);
    ledcWrite(ch_rev, MAX_PWM);
  }
}

void stopAllMotors() {
  ledcWrite(CH_L_FWD, MAX_PWM);
  ledcWrite(CH_L_REV, MAX_PWM);
  ledcWrite(CH_R_FWD, MAX_PWM);
  ledcWrite(CH_R_REV, MAX_PWM);
}

// ==================== Gamepad Processing ====================
void processGamepad(ControllerPtr ctl) {
  leftSpeed = constrain(map(-ctl->axisY(), -512, 512, -MAX_PWM, MAX_PWM), -MAX_PWM, MAX_PWM);
  rightSpeed = constrain(map(-ctl->axisRY(), -512, 512, -MAX_PWM, MAX_PWM), -MAX_PWM, MAX_PWM);

  if (ctl->r1()) {
    ang = ang_init;
    delay(20);
  } else if (ctl->r2()) {
    ang = ang_final;
    delay(20);
  }

  uint8_t dpad = ctl->dpad();
  if (dpad & 0x01) {
    leftSpeed = MODIFIED_PWM_FB;
    rightSpeed = MODIFIED_PWM_FB;
  } else if (dpad & 0x02) {
    leftSpeed = -MODIFIED_PWM_FB;
    rightSpeed = -MODIFIED_PWM_FB;
  } else if (dpad & 0x04){
    leftSpeed = MODIFIED_PWM_Turn;
    rightSpeed = -MODIFIED_PWM_Turn;
  } else if (dpad & 0x08){
    leftSpeed = -MODIFIED_PWM_Turn;
    rightSpeed = MODIFIED_PWM_Turn;
  }

  ang = constrain(ang, 0, 180);
}

// ==================== Setup ====================
void setup() {
  Serial.begin(115200);

  ledcSetup(CH_L_FWD, MOTOR_HZ, MOTOR_BITS);
  ledcSetup(CH_L_REV, MOTOR_HZ, MOTOR_BITS);
  ledcSetup(CH_R_FWD, MOTOR_HZ, MOTOR_BITS);
  ledcSetup(CH_R_REV, MOTOR_HZ, MOTOR_BITS);

  ledcAttachPin(L_IN1, CH_L_FWD);
  ledcAttachPin(L_IN2, CH_L_REV);
  ledcAttachPin(R_IN3, CH_R_FWD);
  ledcAttachPin(R_IN4, CH_R_REV);

  stopAllMotors();

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);

  s1.setPeriodHertz(50);
  s1.attach(SV1_PIN, 500, 2400);

  s1.write(ang_init);

  BP32.setup(&onConnectedController, &onDisconnectedController);
  BP32.enableVirtualDevice(false);
  Serial.println("Waiting for controller...");
}

// ==================== Loop ====================
void loop() {
  BP32.update();
  bool found = false;

  for (auto ctl : myControllers) {
    if (ctl && ctl->isConnected() && ctl->isGamepad()) {
      found = true;
      processGamepad(ctl);
      break;
    }
  }

  if (found) {
    setMotor(CH_L_FWD, CH_L_REV, leftSpeed);
    setMotor(CH_R_FWD, CH_R_REV, rightSpeed);

    s1.write(ang);

    //Serial.printf("L_PWM=%4d R_PWM=%4d\n", applyDeadzone(leftSpeed, DEADZONE), applyDeadzone(rightSpeed, DEADZONE)); //Open to Debug PWM Motor Control
  } else {
    stopAllMotors();
  }

  vTaskDelay(1);
}

// ==================== Bluepad Callbacks ====================
void onConnectedController(ControllerPtr ctl) {
  ControllerProperties props = ctl->getProperties();

  Serial.printf("Controller MAC: {0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X}\n",
                props.btaddr[0], props.btaddr[1], props.btaddr[2],
                props.btaddr[3], props.btaddr[4], props.btaddr[5]);

#ifdef USE_FIXED_ADDR
  if (!addrEqual(props.btaddr, FIXED_ADDR)) {
    Serial.println("Rejected: Unauthorized Mac Address");
  }
#endif

  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == nullptr) {
      myControllers[i] = ctl;
      Serial.printf("Controller accepted | %s\n", ctl->getModelName().c_str());
      return;
    }
  }
}

void onDisconnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == ctl) {
      myControllers[i] = nullptr;
      Serial.println("Controller disconnected");
      stopAllMotors();
      return;
    }
  }
}