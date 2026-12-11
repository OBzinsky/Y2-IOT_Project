// loads I2C library & grove RGB library
#include <Wire.h>
#include "rgb_lcd.h" 

rgb_lcd lcd; // creates LCD object
unsigned long lastLcdUpdate = 0; // stores timestamp of last screen refresh

// Let this tab see the sensor functions defined in your other .ino tabs
String getTemp();
String getHumidity();
String getWaterLevel();


void setupLCD() {
  lcd.begin(16, 2); // initialises screen dimensions
  lcd.setRGB(0, 128, 255); // Optional: sets backlight color, you can change the colour!!!!
  
  // moves cursor to column 0 and prints
  lcd.setCursor(0, 0); 
  lcd.print("Smart Humidifier");

  // moves to column 0 row 1 and displays status message while loop waits for wifi 
  lcd.setCursor(0, 1);
  lcd.print("Connecting to WiFi");
}

void updateLCD() { 
  // Non-blocking 3-second timer so Wi-Fi never lags
  if (millis() - lastLcdUpdate >= 3000) {
    lastLcdUpdate = millis();

    // fetch sensor data
    String temp = getTemp();
    String hum = getHumidity();
    String water = getWaterLevel();

    lcd.clear(); // clears the screen 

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
