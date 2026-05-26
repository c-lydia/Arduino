#include <Arduino.h>

#define LED_PIN 4
#define BTN_PIN 7
#define PIR_DATA_PIN 2
#define TEMP_DATA_PIN A0
#define MOSFET_MOTOR_PIN 3

#define TEMP_THRESHOLD 25.0
#define TEMP_MAX 100.0

#define TEMP_INTERVAL 2000
#define PIR_INTERVAL 200

float temp = 0.0;

int motion_state = 0;
int led_state = LOW;
int motor_enabled = 0;
int current_btn_state = HIGH;
int prev_btn_state = HIGH;

unsigned long last_temp_read = 0;
unsigned long last_pir_read = 0;

void setup() {
    pinMode(LED_PIN, OUTPUT);
    pinMode(BTN_PIN, INPUT_PULLUP);
    pinMode(PIR_DATA_PIN, INPUT);
    pinMode(TEMP_DATA_PIN, INPUT);
    pinMode(MOSFET_MOTOR_PIN, OUTPUT);
  
    Serial.begin(115200);
    Serial.println("Serial started");
}

void loop() {
    current_btn_state = digitalRead(BTN_PIN);
  
    if (current_btn_state == LOW && prev_btn_state == HIGH) {
        led_state = !led_state;
        motor_enabled = led_state;
      
        writeLed(led_state);
        Serial.println(">>> Button toggled");
    }
  
    prev_btn_state = current_btn_state;

    if (millis() - last_pir_read >= PIR_INTERVAL) {
        last_pir_read = millis();
        motion_state = readMotion();
      
        Serial.print(">>> Motion state = ");
        Serial.println(motion_state);
    }

    if (millis() - last_temp_read >= TEMP_INTERVAL) {
        last_temp_read = millis();
        temp = readTemp();
      
        Serial.print(">>> Temp = ");
        Serial.println(temp);
    }

    if (motor_enabled || motion_state) {
        if (temp > TEMP_THRESHOLD) {
            writeMotorFromTemp(temp);
        } else {
            writeMotor(0);
        }
    } else {
        writeMotor(0);
    }

    if (!motor_enabled) {
        writeLed(motion_state ? HIGH : LOW);
    }
}

void writeLed(int state) {
    digitalWrite(LED_PIN, state);
  
    Serial.print(">>> LED state: ");
    Serial.println(state);
}

int readMotion() {
    return digitalRead(PIR_DATA_PIN);
}

float readTemp() {
    int samples = 10;
    long sum = 0;
    
    for (int i = 0; i < samples; i++) {
        sum += analogRead(TEMP_DATA_PIN);
        delay(10);
    }
    
    int raw = sum / samples;
    float voltage = raw * (5.0 / 1023.0);
    float temp = (voltage - 0.5) * 100;
    
    Serial.print(">>> Raw ADC (avg) = ");
    Serial.println(raw);
    Serial.print(">>> Temp = ");
    Serial.println(temp);
    
    return temp;
}

void writeMotor(int speed) {
    speed = constrain(speed, 0, 255);
    analogWrite(MOSFET_MOTOR_PIN, speed);
  
    Serial.print(">>> Motor speed: ");
    Serial.println(speed);
}

void writeMotorFromTemp(float temp) {
    float speed_f = (temp - TEMP_THRESHOLD) / (TEMP_MAX - TEMP_THRESHOLD) * (255 - 100) + 100;
    int speed = (int)constrain(speed_f, 0, 255);
    analogWrite(MOSFET_MOTOR_PIN, speed);
  
    Serial.print(">>> PWM duty cycle %: ");
    Serial.println((speed / 255.0) * 100, 1);
}