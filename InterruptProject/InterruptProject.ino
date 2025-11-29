//Project with interrupt function (much quicker)
#include <Arduino.h>

#define LED_PIN 23
#define TRIG_PIN 13
#define ECHO_PIN 12

hw_timer_t* trigTimer;
volatile unsigned long tRise = 0;
volatile unsigned long tFall = 0;
volatile unsigned long pulseDuration = 0;  // Mudado para unsigned long
volatile bool ready = false;
volatile bool trigState;
unsigned long previousTime;
unsigned long loopCount = 0;
int valorPWM;

void IRAM_ATTR onTrig() {
  trigState = !trigState;
   digitalWrite(TRIG_PIN, trigState);
}

void IRAM_ATTR onEcho() {
  if (digitalRead(ECHO_PIN) == HIGH) {
    tRise = micros();
  } else {
    tFall = micros();
    pulseDuration = tFall - tRise;  // Apenas armazena a duração
    ready = true;
  } 
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);
  pinMode(ECHO_PIN, INPUT);
  trigTimer = timerBegin(1000000);
  timerAttachInterrupt(trigTimer, onTrig);
  timerAlarm(trigTimer, 33333, true, 0);  //tá a fazer 15HZ
  attachInterrupt(digitalPinToInterrupt(ECHO_PIN), onEcho, CHANGE);
  previousTime = millis();
}

void loop() {
  loopCount++;
  long currentTime = millis();
  if (ready) {
    //Calculo da distancia
     float distanceCm = pulseDuration / 58.0;  // Cálculo do float fora da ISR
    Serial.print("Distância = ");
    Serial.print(distanceCm, 2);
    Serial.print(" cm / ");
    if (currentTime - previousTime >= 1000) {
      previousTime = currentTime;
      //Serial Print
      Serial.print(loopCount);
      loopCount=0;
    }
    Serial.println();
    ready = false;
} 
}