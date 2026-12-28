#include <Arduino.h>

constexpr byte TRIG = 9, ECHO = 10, IR = A0, AUDIO = 8, ENABLE = 2;
constexpr int IR_LIMIT = 300;
constexpr unsigned long FRONT_LIMIT_US = 150UL * 58;
unsigned long sampled, logged, sounded;
unsigned int previousHz;
bool active;

unsigned long readEcho() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  return pulseIn(ECHO, HIGH, 25000UL);
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(ENABLE, INPUT_PULLUP);
  pinMode(AUDIO, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  const unsigned long now = millis();
  if (digitalRead(ENABLE) == HIGH) {
    if (active) {
      noTone(AUDIO);
      digitalWrite(LED_BUILTIN, LOW);
      previousHz = 0;
      active = false;
      Serial.println(F("OFF"));
    }
    return;
  }
  if (active && now - sampled < 70) return;
  if (!active) {
    active = true;
    digitalWrite(LED_BUILTIN, HIGH);
    logged = now - 2000UL;
  }
  sampled = now;
  const unsigned long echo = readEcho();
  const int ir = analogRead(IR);
  const bool surface = ir > IR_LIMIT;
  const bool obstacle = echo > 0 && echo < FRONT_LIMIT_US;
  const unsigned int hz = surface ? 400 : obstacle ? 1000 : 0;
  const unsigned long period = surface ? 140 : map(echo, 0, FRONT_LIMIT_US, 210, 840);

  if (!hz) {
    if (previousHz) noTone(AUDIO);
  } else if (previousHz != hz || now - sounded >= period) {
    tone(AUDIO, hz, 80);
    sounded = now;
  }
  previousHz = hz;
  if (now - logged >= 2000UL) {
    logged = now;
    Serial.print(F("cm="));
    if (echo) Serial.print(echo / 58.0, 1);
    else Serial.print(F("NO_ECHO"));
    Serial.print(F(" ir=")); Serial.print(ir);
    Serial.print(F(" front=")); Serial.print(obstacle);
    Serial.print(F(" surface=")); Serial.print(surface);
    Serial.print(F(" Hz=")); Serial.println(hz);
  }
}
