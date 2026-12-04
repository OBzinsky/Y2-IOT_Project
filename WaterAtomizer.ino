/*
  Toggle control for Grove Atomization on ESP32-WROOM
  Press button once to turn ON, press again to turn OFF.
*/
#define LED 32
#define ATOMIZER 25
#define BUTTON 5

bool atomizerOn = false;          // Starts OFF
int buttonState = HIGH;           // Stable debounced state
int lastButtonReading = HIGH;     // Previous raw reading
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setupAtomizer() {
    pinMode(ATOMIZER, OUTPUT);
    pinMode(LED, OUTPUT);
    pinMode(BUTTON, INPUT_PULLUP); // Wire button between GPIO 5 and GND

    // Ensure both atomizer and LED start OFF
    digitalWrite(ATOMIZER, LOW);
    digitalWrite(LED, LOW);
}

void loopAtomizer() {
    int reading = digitalRead(BUTTON);

    // Reset debounce timer if the signal flickers
    if (reading != lastButtonReading) {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) > debounceDelay) {
        // Only act when the debounced state actually changes
        if (reading != buttonState) {
            buttonState = reading;

            // Toggle ON/OFF when button is pressed (LOW)
            if (buttonState == LOW) {
                atomizerOn = !atomizerOn;
                digitalWrite(ATOMIZER, atomizerOn ? HIGH : LOW);
                digitalWrite(LED, atomizerOn ? HIGH : LOW);
            }
        }
    }

    lastButtonReading = reading;
}
