#include <Arduino.h>
#include <HCSR04.h>

#define TRIG 18
#define ECHO 19
#define BUZZER 26
#define LED 2

enum Mode {
  SECURITY,
  NIGHTLIGHT,
};


UltraSonicDistanceSensor sensor(TRIG, ECHO);
Mode currentMode = NIGHTLIGHT;
bool signaled = false;


void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  ledcAttachPin(BUZZER, 0); 
  digitalWrite(LED, HIGH);
  delay(300);
  digitalWrite(LED, LOW);
}



void loop() {
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 's') {
      currentMode = SECURITY;
    } else if (c == 'n') {
      currentMode = NIGHTLIGHT;
    } 
  }

  float dist = sensor.measureDistanceCm();
  
  if (dist > 0 && dist < 75.f) {
    if (currentMode == NIGHTLIGHT) {
      if (!signaled) {
        ledcWriteTone(0, 200);
        digitalWrite(LED, HIGH); 
        esp_sleep_enable_timer_wakeup(500000);
        esp_light_sleep_start();
        ledcWriteTone(0, 0);
        digitalWrite(LED, LOW);
        signaled = true;
        
      }

    } else {
      ledcWriteTone(0, 1000);
      digitalWrite(LED, HIGH); 
    }
  } else {
    ledcWriteTone(0, 0);
    digitalWrite(LED, LOW);
    signaled = false;
  }

  esp_sleep_enable_timer_wakeup(500000);
  esp_light_sleep_start();
}

