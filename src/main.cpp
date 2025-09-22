#include <Arduino.h>

// Kimeneti pin, ahová a MOSFET gate csatlakozik
#define LED_PIN 19

// PWM beállítások
#define PWM_CHANNEL    0
#define PWM_FREQ       1000     // 1 kHz PWM frekvencia
#define PWM_RESOLUTION 10       // 10 bit = 0..1023 duty

// Időzítés
const unsigned long RAMP_TIME = 1800;  // 30 perc = 1800 s
const int MAX_DUTY = 1023;             // 10 bit maximum

unsigned long startMillis;

void setup() {
  // Serial monitor inicializálás
  Serial.begin(115200);
  while(!Serial) { ; }

  // PWM inicializálás
  ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(LED_PIN, PWM_CHANNEL);

  // Startup villogás: 3 villanás, 200 ms-onként
  for (int i = 0; i < 3; i++) {
    ledcWrite(PWM_CHANNEL, MAX_DUTY);   // teljes fény
    delay(200);
    ledcWrite(PWM_CHANNEL, 0);          // kikapcsol
    delay(200);
  }

  startMillis = millis();
}

void loop() {
  unsigned long elapsed = (millis() - startMillis) / 1000; // eltelt idő másodpercben
  unsigned long cycleTime = 2 * RAMP_TIME;  // teljes ciklus = 3600 s (1 óra)

  // Körbeforgó idő (0..3600 s között)
  unsigned long t = elapsed % cycleTime;

  int duty = 0;

  if (t <= RAMP_TIME) {
    // Felfutás 0 → MAX_DUTY
    duty = map(t, 0, RAMP_TIME, 0, MAX_DUTY);
  } else {
    // Lefutás MAX_DUTY → 0
    duty = map(t - RAMP_TIME, 0, RAMP_TIME, MAX_DUTY, 0);
  }

  // PWM érték írása
  ledcWrite(PWM_CHANNEL, duty);

  // Serial monitor kiírása
  int percent = duty * 100 / MAX_DUTY;
  Serial.print("Elapsed: ");
  Serial.print(t);
  Serial.print(" s, PWM duty: ");
  Serial.print(duty);
  Serial.print(" (");
  Serial.print(percent);
  Serial.println("%)");

  delay(1000); // 1 mp-es frissítés
}
