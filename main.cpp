#include <Arduino.h>
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------------- PIN DEFINITIONS ----------------
#define DHTPIN A0
#define DHTTYPE DHT11

const int moistureSensorPin = A1;
const int ldrSensorPin = A2;   // FIXED (Analog pin)

const int relayWaterPump = 22;
const int relayLedPanel = 24;

// ---------------- OBJECTS ----------------
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 20, 4);

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(9600);

  dht.begin();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Starting");
  delay(2000);
  lcd.clear();

  pinMode(relayWaterPump, OUTPUT);
  pinMode(relayLedPanel, OUTPUT);

  pinMode(ldrSensorPin, INPUT);

  // Initial OFF
  digitalWrite(relayWaterPump, LOW);
  digitalWrite(relayLedPanel, LOW);
}

// ---------------- LOOP ----------------
void loop() {

  float temp = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temp) || isnan(humidity)) {
    Serial.println("DHT Error!");
    return;
  }

  int moistureValue = analogRead(moistureSensorPin);
  int lightValue = analogRead(ldrSensorPin);

  // -------- SERIAL DEBUG --------
  Serial.print("Temp: "); Serial.print(temp);
  Serial.print(" | Hum: "); Serial.print(humidity);
  Serial.print(" | Moist: "); Serial.print(moistureValue);
  Serial.print(" | Light: "); Serial.println(lightValue);

  // -------- LCD DISPLAY --------
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp);
  lcd.print("C H:");
  lcd.print(humidity);

  lcd.setCursor(0, 1);
  lcd.print("M:");
  lcd.print(moistureValue);
  lcd.print(" L:");
  lcd.print(lightValue);

  // -------- CONTROL LOGIC --------

  // Soil Moisture Control
  if (moistureValue < 500) {
    digitalWrite(relayWaterPump, HIGH);  // ON
  } else {
    digitalWrite(relayWaterPump, LOW);   // OFF
  }

  // Light Control
  if (lightValue < 300) {
    digitalWrite(relayLedPanel, HIGH);  // ON
  } else {
    digitalWrite(relayLedPanel, LOW);   // OFF
  }

  delay(2000);
}