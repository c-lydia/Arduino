#include <Arduino.h> 

#if defined(ARDUINO_ARCH_ESP32)

#define SETPOINT_POT 34      
#define LDR_SENSOR 35        
#define LED_PIN 25           
#define LED_PWM_CHANNEL 0

const int pwmFreq = 5000;
const int pwmResolution = 8;

float Kp = 0.04f;
int mode = 1;                
int controlSign = -1;

const float yAlpha = 0.15f;
const int errorDeadband = 40;
const int pwmStepLimit = 6;

int lastPwm = 0;
float yFilt = 0.0f;
bool yFiltInit = false;

void printWelcome();
void handleSerialInput();

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(SETPOINT_POT, INPUT);
  pinMode(LDR_SENSOR, INPUT);
  analogReadResolution(12);

  ledcSetup(LED_PWM_CHANNEL, pwmFreq, pwmResolution);
  ledcAttachPin(LED_PIN, LED_PWM_CHANNEL);

  Serial.begin(115200);
  delay(500);
  printWelcome();
}

void printWelcome() {
  Serial.println("\n========== PWM & P-Controller Demo ==========");
  Serial.println("Mode 1: PWM (open-loop) - Pot -> PWM directly");
  Serial.println("Mode 2: P-Control (closed-loop) - Error-based feedback");
  Serial.println("Send 'M' to toggle mode, 'K' to change Kp, 'S' to flip control sign");
  Serial.println("==========================================\n");
}

void loop() {
  int r = analogRead(SETPOINT_POT);              
  int yRaw = analogRead(LDR_SENSOR);

  if (!yFiltInit) {
    yFilt = (float)yRaw;
    yFiltInit = true;
  } else {
    yFilt = yAlpha * (float)yRaw + (1.0f - yAlpha) * yFilt;
  }
  int y = (int)yFilt;

  int u_pwm = 0;

  if (mode == 1) {
    u_pwm = map(r, 0, 4095, 0, 255);
    lastPwm = u_pwm;
    ledcWrite(LED_PWM_CHANNEL, u_pwm);

    Serial.print("[MODE 1: PWM] ");
    Serial.print("Pot = "); 
    Serial.print(r);
    Serial.print(" -> PWM = "); 
    Serial.println(u_pwm);
  } else if (mode == 2) {
    int e = r - y;

    if (abs(e) < errorDeadband) {
      e = 0;
    }

    int uTarget = controlSign * (int)(Kp * e);
    uTarget = constrain(uTarget, 0, 255);

    if (uTarget > lastPwm + pwmStepLimit) {
      u_pwm = lastPwm + pwmStepLimit;
    } else if (uTarget < lastPwm - pwmStepLimit) {
      u_pwm = lastPwm - pwmStepLimit;
    } else {
      u_pwm = uTarget;
    }

    lastPwm = u_pwm;
    ledcWrite(LED_PWM_CHANNEL, u_pwm);

    Serial.print("[MODE 2: P-ctrl] ");
    Serial.print("r = "); 
    Serial.print(r);
    Serial.print(" >>>> raw y = "); Serial.print(yRaw);
    Serial.print(" >>>> y = "); Serial.print(y);
    Serial.print(" >>>> e = "); Serial.print(e);
    Serial.print(" >>>> u = "); Serial.print(u_pwm);
    Serial.print(" (Kp = "); Serial.print(Kp); Serial.println(")");
  }
  handleSerialInput();

  delay(50);
}

void handleSerialInput() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    
    if (cmd == 'M' || cmd == 'm') {
      mode = (mode == 1) ? 2 : 1;
      printWelcome();
      Serial.print("Switched to MODE ");
      Serial.println(mode);
    } else if (cmd == 'K' || cmd == 'k') {
      Serial.println("Enter Kp value (0.005 to 0.20): ");
      while (Serial.available() == 0) delay(10);
      float newKp = Serial.parseFloat();
      if (newKp >= 0.005 && newKp <= 0.20) {
        Kp = newKp;
        Serial.print("Kp set to: ");
        Serial.println(Kp);
      } else {
        Serial.println("Invalid Kp (range 0.005-0.20)");
      }
    } else if (cmd == 'S' || cmd == 's') {
      controlSign = -controlSign;
      Serial.print("controlSign = ");
      Serial.println(controlSign);
    }
  }
}

#endif