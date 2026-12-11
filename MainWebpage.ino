// This code is derived from the HelloServer Example 
// in the (ESP32) WebServer library .
//
// It hosts a webpage which has one temperature reading to display.
// The webpage is always the same apart from the reading which would change.
// The getTemp() function simulates getting a temperature reading.
// homePage.h contains 2 constant string literals which is the two parts of the
// webpage that never change.
// handleRoot() builds up the webpage by adding as a C++ String:
// homePagePart1 + getTemp() +homePagePart2 
// It then serves the webpage with the command:  
// server.send(200, "text/html", message);
// Note the text is served as html.
//
// Replace the code in the homepage.h file with your own website HTML code.
// 
// This example requires only an ESP32 and download cable. No other hardware is reuired.
// A wifi SSID and password is required.
// Written by: Natasha Rohan  12/3/23
// Adapted by: Oliver Brzezinski 9/11/26 

// Libraries Used
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <DHT.h>
#include <DFRobot_DHT11.h>
#include "ThingSpeak.h"
#include "homepage.h"

// forward declarations,
// tells compiler that the other functions exist in another castle
void setupWaterLevelSensor();
String getWaterLevel();
void setupLCD();
void updateLCD();

#define DHTPIN 16         // Pin connected to the SIG wire of Grove DHT11
#define DHTTYPE DHT11    // Telling the library you are using a DHT11
DHT dht(DHTPIN, DHTTYPE);
DFRobot_DHT11 DHT;

const char* ssid = "sand";
const char* password = "9znt1234";

WebServer server(80); // sets up web server on standard HTTP port 80

// ThingSpeak Integration
unsigned long myChannelNumber = 3603761;
const char* APIKEY = "626PSBN27HXY3HZO";

WiFiClient tsClient; // network client ThingSpeak uses for data transfer

unsigned long lastThingSpeakTime = 0;
const unsigned long thingSpeakInterval = 10000;

//temp function to simulate temp sensor
String getTemp() {
  float Temperature = dht.readTemperature();

  // if temp reading is not a number display error
  if (isnan(Temperature)) {
    Serial.println("Error: Failed to read from DHT11 sensor!");
    return "Error (Check Sensor)"; 
  }

  // Convert the float to a String with 1 decimal place (matching your original "25.4" format)
  return String(Temperature, 1);
}

//temp function to get humidity reading
String getHumidity() {
  float Humidity = dht.readHumidity();
  
  // if humidity is not a number display an error
  if (isnan(Humidity)) {
    Serial.println("Error: Failed to read humidity from DHT11 sensor!");
    return "Error (Check Sensor)";
  }

  //Convert the float to a string with no decimal place
  return String(Humidity, 0);
}

// HandleRoot runs when someone visits the webpage + it stiches .h together
void handleRoot() {
  String message = homePagePart1 + getTemp() + homePagePart2 + getHumidity() + homePagePart3 + getWaterLevel() + homePagePart4;
  server.send(200, "text/html", message);
}

//Handle X's run when /temp on webpage is visited and auto updates the readings
void handleTemp() {
  server.send(200, "text/plain", getTemp());
}

void handleHumidity() {
  server.send(200, "text/plain", getHumidity());
}

void handleWaterLevel() {
  server.send(200, "text/plain", getWaterLevel());
}

// handleNotFound runs if user types a URL that doesnt exist, it shows an error
void handleNotFound() {
  String message = "File Not Found\n\n";
  message += "URI: ";
  message += server.uri();
  message += "\nMethod: ";
  message += (server.method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += server.args();
  message += "\n";
  for (uint8_t i = 0; i < server.args(); i++) {
    message += " " + server.argName(i) + ": " + server.arg(i) + "\n";
  }
  server.send(404, "text/plain", message);
}


void sendToThingSpeak() { // helper function for thingspeak to not freeze the server
  if (WiFi.status() != WL_CONNECTED) return; // exits instantly if WiFi is dropped to not freeze the esp32 

  // reads values from sensors for webpage & ThingSpeak
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  float w = getWaterLevel().toFloat(); // water level reading string to number

  // avoider for sending nan values
  if(!isnan(t)) {
    ThingSpeak.setField(1, t);
  }
  if (!isnan(h)) {
    ThingSpeak.setField(2, h);
  }
  ThingSpeak.setField(3, w);

  //pushes all three values to ThingSpeak at once, either prints 200 for success or error to serial monitor
  int status = ThingSpeak.writeFields(3603761, "626PSBN27HXY3HZO");

  if (status == 200) {
    Serial.println("ThingSpeak channel updated successfully.");
  } else {
    Serial.println("Failed to update ThingSpeak. HTTP error code" + String(status));
  }
}

void setup(void) {
  // sensor startups
  setupAtomizer(); // atomizer start
  Serial.begin(115200); // baud rate
  dht.begin(); // dht 11 start
  setupLCD();  // LCD display start
  setupWaterLevelSensor(); // water level sensor start

  // wifi startups
  WiFi.mode(WIFI_STA); // connects to a router rather than network, loops every half second until it connects 
  WiFi.begin(ssid, password);
  Serial.println("");

  // Wait for connection
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // registers esp32 on the network
  if (MDNS.begin("esp32")) {
    Serial.println("MDNS responder started");
  }

  // links web addresses to their handler functions
  server.on("/", handleRoot);
  server.on("/temp", handleTemp);
  server.on("/humidity", handleHumidity);
  server.on("/water", handleWaterLevel);
  server.on("/inline", []() {
    server.send(200, "text/plain", "this works as well");
  });
  server.onNotFound(handleNotFound);

  server.begin(); // launches the server
  Serial.println("HTTP server started");

  //ThingSpeak Initialisation
  ThingSpeak.begin(tsClient);  
}

void loop(void) {

  server.handleClient(); // Listens for incoming browser requests & triggers

  // continous logic for atomizer and updates the LCD screen
  loopAtomizer(); 
  updateLCD();
  
  // non blocking timer to not freeze the webpage for 10 seconds,
  // this is a replacement for delay()
  // millis checks internal clock and once 10 seconds have passed it resets timer & calls sendtothingspeak 
  if (millis() - lastThingSpeakTime >= thingSpeakInterval) {
    lastThingSpeakTime = millis ();
    sendToThingSpeak();
  }

  delay(2); //allow the cpu to switch to other tasks
}
