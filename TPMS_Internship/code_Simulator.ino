
#include <Wire.h>
#include <SSD1306Ascii.h>
#include <SSD1306AsciiWire.h>

#define BMP 0x77
#define RED_LED D7
#define GREEN_LED D4
#define BLUE_LED D2

SSD1306AsciiWire oled;

int16_t AC1, AC2, AC3;
int16_t bmpB1, bmpB2, bmpMB, bmpMC, bmpMD;
uint16_t AC4, AC5, AC6;

int32_t B5;

void warningLED(int pressureValue) {

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BLUE_LED, LOW);

  if (pressureValue < 400 || pressureValue > 750) {
    digitalWrite(RED_LED, HIGH);
  }
  else if (pressureValue < 450 || pressureValue > 700) {
    digitalWrite(BLUE_LED, HIGH);
  }
  else {
    digitalWrite(GREEN_LED, HIGH);
  }
}

uint8_t read8(byte reg) {
  Wire.beginTransmission(BMP);
  Wire.write(reg);
  Wire.endTransmission();

  Wire.requestFrom((uint8_t)BMP, (uint8_t)1);

  if (Wire.available()) {
    return Wire.read();
  }

  return 0;
}

void writeReg(byte reg, byte value) {
  Wire.beginTransmission(BMP);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

uint16_t read16(byte reg) {
  Wire.beginTransmission(BMP);
  Wire.write(reg);
  Wire.endTransmission();

  Wire.requestFrom((uint8_t)BMP, (uint8_t)2);

  if (Wire.available() < 2) return 0;

  uint16_t value = Wire.read() << 8;
  value |= Wire.read();

  return value;
}

uint32_t read24(byte reg) {
  Wire.beginTransmission(BMP);
  Wire.write(reg);
  Wire.endTransmission();

  Wire.requestFrom((uint8_t)BMP, (uint8_t)3);

  if (Wire.available() < 3) return 0;

  uint32_t value = (uint32_t)Wire.read() << 16;
  value |= (uint32_t)Wire.read() << 8;
  value |= Wire.read();

  return value;
}

bool readCalibration() {
  AC1 = (int16_t)read16(0xAA);
  AC2 = (int16_t)read16(0xAC);
  AC3 = (int16_t)read16(0xAE);
  AC4 = read16(0xB0);
  AC5 = read16(0xB2);
  AC6 = read16(0xB4);

  bmpB1 = (int16_t)read16(0xB6);
  bmpB2 = (int16_t)read16(0xB8);
  bmpMB = (int16_t)read16(0xBA);
  bmpMC = (int16_t)read16(0xBC);
  bmpMD = (int16_t)read16(0xBE);

  return AC4 != 0 && AC5 != 0 && AC6 != 0;
}

int32_t readTemperature() {
  writeReg(0xF4, 0x2E);
  delay(5);

  int32_t UT = read16(0xF6);

  int32_t X1 = ((UT - AC6) * (int32_t)AC5) >> 15;
  int32_t X2 = ((int32_t)bmpMC * 2048) / (X1 + bmpMD);

  B5 = X1 + X2;

  return (B5 + 8) >> 4;
}

int32_t readPressure() {
  int32_t B6 = B5 - 4000;

  int32_t X1 = ((int32_t)bmpB2 * ((B6 * B6) >> 12)) >> 11;
  int32_t X2 = ((int32_t)AC2 * B6) >> 11;
  int32_t X3 = X1 + X2;

  int32_t B3 = ((((int32_t)AC1 * 4 + X3) + 2) >> 2);

  X1 = ((int32_t)AC3 * B6) >> 13;
  X2 = ((int32_t)bmpB1 * ((B6 * B6) >> 12)) >> 16;
  X3 = (X1 + X2 + 2) >> 2;

  uint32_t B4 = ((uint32_t)AC4 *
                 (uint32_t)(X3 + 32768)) >> 15;

  writeReg(0xF4, 0x34);
  delay(5);

  uint32_t UP = read24(0xF6) >> 8;

  uint32_t B7 = (UP - B3) * 50000UL;

  int32_t p;

  if (B7 < 0x80000000UL) {
    p = (B7 * 2) / B4;
  } else {
    p = (B7 / B4) * 2;
  }

  X1 = (p >> 8) * (p >> 8);
  X1 = (X1 * 3038) >> 16;
  X2 = (-7357 * p) >> 16;

  p += (X1 + X2 + 3791) >> 4;

  return p;
}

void setup() {

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);

  warningLED(3);
  Serial.begin(115200);
  delay(1000);

  Wire.setSDA(PB9);
  Wire.setSCL(PB8);
  Wire.begin();
  Wire.setClock(100000);

  oled.begin(&Adafruit128x64, 0x3C);
  oled.setFont(System5x7);
  oled.clear();

  oled.println("TPMS PROJECT");
  oled.println("BMP180 TEST");

  Serial.println("TPMS SYSTEM STARTING");

  uint8_t chipID = read8(0xD0);

  Serial.print("BMP180 CHIP ID: 0x");
  Serial.println(chipID, HEX);

  if (chipID != 0x55) {
    oled.clear();
    oled.println("BMP180 ERROR");
    Serial.println("INVALID CHIP ID");
    return;
  }

  if (!readCalibration()) {
    oled.clear();
    oled.println("CALIBRATION ERROR");
    Serial.println("CALIBRATION ERROR");
    return;
  }

  oled.clear();
  oled.println("BMP180 READY");
  Serial.println("BMP180 READY");

  delay(1500);
}

void loop() {
  if (read8(0xD0) != 0x55) {
    delay(1000);
    return;
  }

  int32_t temp = readTemperature();
  int32_t pressure = readPressure();

  int pressureValue = pressure/100;

  warningLED(pressureValue);

  Serial.print("Temperature: ");
  Serial.print(temp / 10);
  Serial.print(".");
  Serial.print(abs(temp % 10));
  Serial.println(" C");

  Serial.print("Pressure: ");
  Serial.print(pressure / 100);
  Serial.println(" hPa");

  oled.clear();

  oled.println("TPMS MONITOR");
  oled.println("-------------");

  oled.print("Temp: ");
  oled.print(temp / 10);
  oled.print(".");
  oled.print(abs(temp % 10));
  oled.println(" C");

  oled.print("Pressure: ");
  oled.print(pressure / 100);
  oled.println(" hPa");

  oled.println("BMP180 ACTIVE");



  delay(2000);
}
