#include <Arduino.h>
#include <ESP32Servo.h>

// PINES
#define RED_LED     12
#define GREEN_LED   13
#define BLUE_LED    14
#define SERVO1_PIN  21
#define SERVO2_PIN  22

// TIEMPOS
#define TICK_ROJO      1000UL
#define TICK_VERDE     5000UL
#define TICK_BLUE      10000UL
#define TICK_SERVO     15UL

Servo servo1, servo2;

// Contadores 
unsigned long RED_COUNT    = 0;
unsigned long GREEN_COUNT  = 0;
unsigned long BLUE_COUNT   = 0;
unsigned long SERVO_COUNT  = 0;

// Estados de los leds
bool RED_STATE = false, GREEN_STATE = false, BLUE_STATE = false;

int pos1 = 0, dir1 = 1;
int pos2 = 0, dir2 = 1;

void control_led(uint32_t led, bool &state, const char *name)
{
  state = !state;
  digitalWrite(led,state);
  Serial.print("LED ");
  Serial.print(name);
  Serial.println(state ? ": ON" : ": OFF");
  
}
void control_servo(Servo Serv, int &pos, int &dir, const char *name)
{
  if (pos == 0)
  {
    Serial.print("Servo #");
    Serial.print(name);
    Serial.println(": 0 -> 180");
    dir = 1;
  }
  if (pos == 180)
  {
    Serial.print("Servo #");
    Serial.print(name);
    Serial.println(": 180 -> 0");
    dir = -1;
  }
  Serv.write(pos);
  pos += dir;
}

void setup()
{
  Serial.begin(115200);
  Serial.println("wawaawa");
  pinMode(RED_LED, OUTPUT);
  digitalWrite(RED_LED, LOW);
  pinMode(GREEN_LED, OUTPUT);
  digitalWrite(GREEN_LED, LOW);
  pinMode(BLUE_LED, OUTPUT);
  digitalWrite(BLUE_LED, LOW);

  servo1.setPeriodHertz(50);
  servo1.attach(SERVO1_PIN, 500, 2400);
  servo2.setPeriodHertz(50);
  servo2.attach(SERVO2_PIN, 500, 2400);
}

void loop()
{
  unsigned long currentMillis = millis();

  if (currentMillis - RED_COUNT >= TICK_ROJO)
  {
    RED_COUNT += TICK_ROJO;
    control_led(RED_LED, RED_STATE, "ROJO");
  }

  if (currentMillis - GREEN_COUNT >= TICK_VERDE)
  {
    GREEN_COUNT += TICK_VERDE;
    control_led(GREEN_LED, GREEN_STATE, "VERDE");
  }

  if (currentMillis - BLUE_COUNT >= TICK_BLUE)
  {
    BLUE_COUNT += TICK_BLUE;
    control_led(BLUE_LED, BLUE_STATE, "BLUE");
  }

  if (currentMillis - SERVO_COUNT >= TICK_SERVO)
  {
    SERVO_COUNT += TICK_SERVO;
    control_servo(servo1, pos1, dir1, "1");
    control_servo(servo2, pos2, dir2, "2");
  }
}
