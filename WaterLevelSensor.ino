#include <Wire.h> // loads I2C so esp32 can talk to the sensor over 2 wires

#define THRESHOLD           100 // decides whether plate is submerged in water
#define ATTINY1_HIGH_ADDR   0x78 // I2C address for chip reading the top 12 pads
#define ATTINY2_LOW_ADDR    0x77 // I2C address for chip reading the bottom 8 pads

// arrays that store temp raw capacitance readings from each of the 20 pads
unsigned char low_data[8] = {0};
unsigned char high_data[12] = {0};

// helper function
bool getHigh12SectionValue(void) {
  memset(high_data, 0, sizeof(high_data)); // clears out old data by filling the array with zeros
  uint8_t count = Wire.requestFrom(ATTINY1_HIGH_ADDR, 12); // asks top chip for 12 bytes once per pad
  
  // checks if all 12 bytes arrived, otherwise sensor is unplugged, loose and returns an error
  if (count != 12) {
    return false;
  }

  // reads incoming byte into highdata[] 
  for (int i = 0; i < 12; i++) { 
    high_data[i] = Wire.read();
  }
  return true;
}

// same thing as High section except for the bottom 8 pads
bool getLow8SectionValue(void) {
  memset(low_data, 0, sizeof(low_data));
  uint8_t count = Wire.requestFrom(ATTINY2_LOW_ADDR, 8);
  if (count != 8) {
    return false;
  }
  for (int i = 0; i < 8; i++) {
    low_data[i] = Wire.read();
  }
  return true;
}

// setup
void setupWaterLevelSensor() {
  Wire.begin(); // SDA = GPIO 21, SCL = GPIO 22 on ESP32
}

// calculates percentages
String getWaterLevel() { 
  if (!getLow8SectionValue() || !getHigh12SectionValue()) { // if either half fails its an error
    Serial.println("Error: Failed to read from Water Level sensor!");
    return "Error (Check Sensor)";
  }

  uint32_t touch_val = 0; // creates 32 bit binary number, each bit represents one of 20 pads, 1 = wet, 0 = dry
  uint8_t trig_section = 0; // if wet this shifts all bits right to inspect next pad up

  for (int i = 0; i < 8; i++) {
    if (low_data[i] > THRESHOLD) {
      touch_val |= (1 << i);
    }
  }
  for (int i = 0; i < 12; i++) {
    if (high_data[i] > THRESHOLD) {
      touch_val |= ((uint32_t)1 << (8 + i));
    }
  }

  while (touch_val & 0x01) {
    trig_section++;
    touch_val >>= 1;
  }

  // converts to percentage
  int levelPercent = trig_section * 5;
  Serial.print("Water level = ");
  Serial.print(levelPercent);
  Serial.println("%");

  return String(levelPercent);
}
