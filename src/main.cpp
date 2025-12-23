#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN D2          // ใช้ D2 เท่านั้น
#define DHTTYPE DHT11

LiquidCrystal_I2C lcd(0x3F, 16, 2);
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);

  Wire.begin(D5, D6);      // SDA, SCL
  lcd.init();
  lcd.backlight();

  delay(2000);             // สำคัญมาก
  dht.begin();

  lcd.print("DHT11 Ready");
  Serial.println("DHT11 Ready");
  delay(1500);
  lcd.clear();
}

void loop() {
  delay(2000);             // DHT11 ต้อง 2 วินาที

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT11!");
    lcd.clear();
    lcd.print("Sensor Error");
    return;
  }

  // แสดง Serial
  Serial.print("Humidity: ");
  Serial.print(h, 1);
  Serial.print("% | Temperature: ");
  Serial.print(t, 2);
  Serial.println(" C");

  // LCD บรรทัดที่ 1
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(t, 1);
  lcd.print((char)223);   // °
  lcd.print("C   ");

  // LCD บรรทัดที่ 2
  lcd.setCursor(0, 1);
  lcd.print("Humi: ");
  lcd.print(h, 1);
  lcd.print(" %   ");
}
