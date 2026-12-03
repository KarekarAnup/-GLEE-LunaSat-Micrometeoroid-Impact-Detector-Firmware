#include <Wire.h>
#include <math.h>

#define MPU6050_ADDR 0x69

#define DELTA_THRESHOLD_G 0.5   // spike above "rest" that counts as an impact
#define EVENT_WINDOW_MS   250   // capture the peak during this window
#define COOLDOWN_MS       100   // then ignore echoes (no double counting)

int16_t read16() {
  uint8_t hb = Wire.read();
  uint8_t lb = Wire.read();
  return (hb << 8) | lb;
}

float readMagG() {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU6050_ADDR, 6);
  float ax = read16() / 4096.0;   // ±8g range (strong hits won't clip)
  float ay = read16() / 4096.0;
  float az = read16() / 4096.0;
  return sqrt(ax * ax + ay * ay + az * az);
}

float restG;
int impacts = 0;
unsigned long lastBeat = 0;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x6B); Wire.write(0x00); Wire.endTransmission();  // wake

  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x1C); Wire.write(0x10); Wire.endTransmission();  // ±8g

  // Calibrate "rest" baseline — keep the board STILL!
  long s = 0;
  for (int i = 0; i < 50; i++) { s += readMagG(); delay(2); }
  restG = s / 50.0;

  Serial.println("=== LUNASAT IMPACT DETECTOR ===");
  Serial.print("Rest baseline: "); Serial.print(restG); Serial.println(" g");
  Serial.println("ARMED! Tap or gently drop-test the board.");
}

void loop() {
  float mag = readMagG();

  if (mag > restG + DELTA_THRESHOLD_G) {
    // IMPACT! Capture the peak amplitude
    float peak = mag;
    unsigned long t0 = millis();
    while (millis() - t0 < EVENT_WINDOW_MS) {
      float m = readMagG();
      if (m > peak) peak = m;
    }
    impacts++;
    Serial.print("*** IMPACT #"); Serial.print(impacts);
    Serial.print(" | t="); Serial.print(t0 / 1000.0); Serial.print("s");
    Serial.print(" | peak="); Serial.print(peak); Serial.println(" g ***");
    delay(COOLDOWN_MS);
  }

  // Heartbeat so you know it's listening
  if (millis() - lastBeat > 3000) {
    lastBeat = millis();
    Serial.print("[armed] impacts: ");
    Serial.println(impacts);
  }
}