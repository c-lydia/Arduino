#include <Arduino.h>

#if !defined(ARDUINO_ARCH_ESP32)

#define UART_LED_PIN 13

char incoming_data;

void setup() {
    Serial.begin(9600);
    pinMode(UART_LED_PIN, OUTPUT);
}

void loop() {
    if (Serial.available() > 0) {
        incoming_data = Serial.read();
        
        if (incoming_data == 'H') {
            digitalWrite(UART_LED_PIN, HIGH);
        } else if (incoming_data == 'L') {
            digitalWrite(UART_LED_PIN, LOW);
        }

        Serial.print("Incoming data: ");
        Serial.print(incoming_data);
        Serial.print(" -> LED state: ");
        Serial.println(digitalRead(UART_LED_PIN));
    }
}

#endif