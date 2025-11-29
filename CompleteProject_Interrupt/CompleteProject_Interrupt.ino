//Code using interrupt function (much quicker)
//This project also includes a LED to show everything and some other functions
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

//LED pins
#define LED_PIN_1 26
#define LED_PIN_2 25
#define LED_PIN_3 33
#define LED_PIN_4 32
#define LED_PIN_5 18
#define LED_PIN_6 19
#define LED_PIN_7 23
#define LED_PIN_8 22
#define Num_Led 8

int LED_PIN[Num_Led] = { LED_PIN_1, LED_PIN_2, LED_PIN_3,
  LED_PIN_4, LED_PIN_5, LED_PIN_6, LED_PIN_7, LED_PIN_8 };

//SONAR Pins
#define TRIG_PIN 13
#define ECHO_PIN 12

//OLED Pins and Configurations
#define SCREEN_WIDTH 128  // width in pixels
#define SCREEN_HEIGHT 64  // height in pixels
#define OLED_SDA_PIN 14
#define OLED_SCL_PIN 27
#define OLED_RESET -1
// SDA connected to GPIO14
// SCL connected to GPIO27
// There is no reset pin

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

hw_timer_t* trigTimer;
volatile unsigned long tRise = 0;
volatile unsigned long tFall = 0;
volatile unsigned long pulseDuration = 0;  // Changed to unsigned long
volatile bool ready = false;
volatile bool trigState;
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
    pulseDuration = tFall - tRise;  // Only stores duration
    ready = true;
    }
  }

void setup() {
  int i;
  //Sonar
  pinMode(TRIG_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);
  pinMode(ECHO_PIN, INPUT);
  //Serial
  Serial.begin(115200);
  //LED
  for (i = 0; i < Num_Led; i++) {
    pinMode(LED_PIN[i], OUTPUT);
  }
  //ledcAttach(LED_PIN, 1000, 8);
  //Internal Interrupt and timers
  trigTimer = timerBegin(1000000);
  timerAttachInterrupt(trigTimer, onTrig);
  timerAlarm(trigTimer, 33333, true, 0);  // 15HZ

  //External Interrupt
  attachInterrupt(digitalPinToInterrupt(ECHO_PIN), onEcho,
CHANGE);
//OLED
  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {  // 0x3C address
    Serial.println("SSD1306 allocation failed");
    for (;;)
      ;  // If it fails, stops here
  }
  display.clearDisplay();
  display.setTextSize(2);
display.setTextColor(SSD1306_WHITE);
display.setCursor(0, 0);
display.println("Inicializando...");
display.display();
}

void loop() {
  int i;
if (ready) {
    float distanceCm = pulseDuration / 58.0;  // Distance calculation
    //valorPWM = (distanceCm * 250)/255; //Simple rule of the three to have pwm in accordance to the distance
    //ledcWrite(LED_PIN, valorPWM);
    int range = (8 * distanceCm) / 100;
    if (range > 8)
      range = 8;
    for (i = 0; i < range; i++) {
      digitalWrite(LED_PIN[i], HIGH);
    }
    for (i = range; i < Num_Led; i++) {
      digitalWrite(LED_PIN[i], LOW);
    }
    Serial.print("Distância = ");
    Serial.print(distanceCm, 2);
    Serial.println(" cm");

    // LED display
    if (distanceCm > 250) {
      display.clearDisplay();
      display.setTextSize(2);
      display.setTextColor(BLACK, WHITE);
      display.setCursor(0, 0);
      display.println("ERRO");
      display.display();
    } else {
      display.clearDisplay();
      display.setCursor(0, 0);
      display.setTextSize(2);
      display.setTextColor(WHITE, BLACK);
      display.print("Dist:");
      display.setCursor(0, 30);
      display.setTextSize(3);
      display.print(distanceCm, 1);
      display.print("cm");
      display.display();
  } 
}
  ready = false;
}