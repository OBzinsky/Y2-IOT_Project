#include <Wire.h>
#include "rgb_lcd.h"

rgb_lcd lcd;
unsigned long lastLcdUpdate = 0;

// Let this tab see the sensor functions defined in your other .ino tabs
String getTemp();
String getHumidity();
String getWaterLevel();

void setupLCD() {
  lcd.begin(16, 2);
  lcd.setRGB(0, 128, 255); // Optional: sets backlight color
  lcd.setCursor(0, 0);
  lcd.print("Smart Humidifier");
  lcd.setCursor(0, 1);
  lcd.print("Connecting to WiFi");
}

void updateLCD() {
  // Non-blocking 3-second timer so Wi-Fi never lags
  if (millis() - lastLcdUpdate >= 3000) {
    lastLcdUpdate = millis();

    String temp = getTemp();
    String hum = getHumidity();
    String water = getWaterLevel();

    lcd.clear();

    // Row 0: Temperature & Humidity (e.g., "T:22.5C H:71%")
    lcd.setCursor(0, 0);
    lcd.print("T:");
    lcd.print(temp);
    lcd.print("C H:");
    lcd.print(hum);
    lcd.print("%");

    // Row 1: Water Level (e.g., "Water: 45%")
    lcd.setCursor(0, 1);
    lcd.print("Water: ");
    lcd.print(water);
    if (water != "Error (Check Sensor)") {
      lcd.print("%");
    }
  }
}
