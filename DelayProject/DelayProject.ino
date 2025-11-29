//Code with delay function (much slower)

#include <Arduino.h>

#define TRIG_PIN 13
#define ECHO_PIN 12

unsigned long lastReadTime;
const unsigned long readInterval = 66;  // 1000ms / 15Hz ≈ 66ms
unsigned long previousTime;
unsigned long duracao;  // duração do pulso HIGH em μs
float distancia;        // distância calculada em cm
unsigned long loopInc=0;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.begin(115200);
  lastReadTime = millis();
  previousTime = millis();
}

void loop() {
  unsigned long currentTime = millis();
  loopInc++;
  if (currentTime - lastReadTime >= readInterval) {
    lastReadTime = currentTime;
    // 1) Gera o pulso de Trigger de 10 μs
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);
    distancia = pulseIn(ECHO_PIN, HIGH) / 58.0;
    Serial.print("Distância = ");
  Serial.print(distancia);
  Serial.println(" cm / ");
}
  if (currentTime - previousTime >= 1000) {
    previousTime = currentTime;
    Serial.println(loopInc);
    loopInc = 0;
  } 
}