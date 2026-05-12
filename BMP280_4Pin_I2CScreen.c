#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h> // Nutze BME280 Library (geht oft für beide)

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define LED_PIN 4

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_BME280 bme; 

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  // Display initialisieren
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED nicht gefunden"));
    for(;;);
  }

  // Sensor initialisieren
  // Wichtig: Die Adresse ist meist 0x76 oder 0x77
  unsigned status = bme.begin(0x76); 
  if (!status) {
    Serial.println("Kein Sensor gefunden! Prüfe Verkabelung oder Adresse 0x77");
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  digitalWrite(LED_PIN, HIGH); // LED an beim Messen

  float t = bme.readTemperature();
  float p = bme.readPressure() / 100.0F;
  float h = bme.readHumidity(); // Nur beim BME280 sinnvoll

  display.clearDisplay();
  
  // Header
  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("GY-280 SENSOR TEST");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  // Temperatur
  display.setCursor(0, 18);
  display.setTextSize(2);
  display.print(t, 1);
  display.println(" C");

  // Luftdruck & Feuchtigkeit
  display.setTextSize(1);
  display.setCursor(0, 40);
  display.print("Druck: "); display.print(p, 0); display.println(" hPa");
  
  display.setCursor(0, 52);
  display.print("Feucht: "); display.print(h, 0); display.println(" %");

  display.display();

  delay(500);
  digitalWrite(LED_PIN, LOW);
  delay(1500); // Alle 2 Sekunden messen
}
