
#include <LiquidCrystal.h>
#include <math.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

#define NTC_PIN A0

#define R_FIXED 10000.0
#define R_NOMINAL 10000.0
#define T_NOMINAL 298.15
#define BETA 3950.0

#define HIGH_TEMP 45.0
#define RESET_TEMP 43.0

bool warning = false;

float readTemperature()
{
  int adc = analogRead(NTC_PIN);

  if (adc <= 0 || adc >= 1023)
    return -999;

  float resistance = R_FIXED * (1023.0 - adc) / adc;

  float temperature;

  temperature = resistance / R_NOMINAL;
  temperature = log(temperature);
  temperature = temperature / BETA;
  temperature = temperature + (1.0 / T_NOMINAL);

  temperature = (1.0 / temperature) - 273.15;

  return temperature;
}

void setup()
{
  lcd.begin(16, 2);

  lcd.setCursor(0, 0);
  lcd.print("BMS Monitoring");

  lcd.setCursor(0, 1);
  lcd.print("Initializing");

  delay(2000);
  lcd.clear();
}

void loop()
{
  float temp = readTemperature();

  if (temp == -999)
  {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error");
    delay(1000);
    return;
  }

  if (temp >= HIGH_TEMP)
    warning = true;

  if (temp <= RESET_TEMP)
    warning = false;

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp, 1);
  lcd.write(byte(223));
  lcd.print("C   ");

  lcd.setCursor(0, 1);

  if (warning)
  {
    lcd.print("HIGH TEMPERATURE");
  }
  else
  {
    lcd.print("Battery Normal  ");
  }

  delay(500);
}
