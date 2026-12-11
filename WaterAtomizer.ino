/*
  Toggle control for Grove Atomization on ESP32-WROOM
  Press button once to turn ON, press again to turn OFF.
*/
#define LED 32
#define ATOMIZER 25
#define BUTTON 5

bool atomizerOn = false;          // tracks whether atomizer is on or off
int buttonState = HIGH;           // Stable debounced state
int lastButtonReading = HIGH;     // tracks buttons current status

// timers used to filter out bouncing
unsigned long lastDebounceTime = 0; 
const unsigned long debounceDelay = 50;

// function also called in main
void setupAtomizer() {
    // configures pins 25 and 32 to send signal out 
    pinMode(ATOMIZER, OUTPUT);
    pinMode(LED, OUTPUT);

    // configures pin 5 as input and turns on an internal resistor inside the esp32 that pulls voltage high when button is untouched.
    // if button is press it connects pin 5 to gnd
    pinMode(BUTTON, INPUT_PULLUP); 

    // Ensure both atomizer and LED start OFF
    digitalWrite(ATOMIZER, LOW);
    digitalWrite(LED, LOW);
}

// runs over and over in main
void loopAtomizer() {
    int reading = digitalRead(BUTTON); // checks current voltage on pin 5

    // Reset debounce timer if the signal flickers
    if (reading != lastButtonReading) {
        lastDebounceTime = millis();
    }

    // if button has been steady for 50ms then its legitimate
    if ((millis() - lastDebounceTime) > debounceDelay) {
        // Only act when the debounced state actually changes
        if (reading != buttonState) {
            buttonState = reading;

            // Toggle ON/OFF when button is pressed (LOW)
            if (buttonState == LOW) {
                atomizerOn = !atomizerOn; // flips boolean state
                digitalWrite(ATOMIZER, atomizerOn ? HIGH : LOW);
                digitalWrite(LED, atomizerOn ? HIGH : LOW);
            }
        }
    }

    lastButtonReading = reading; // saves current reading so it can be compared on next loop cycle
}
