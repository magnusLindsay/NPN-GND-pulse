// --- HARDWARE CONFIGURATION ---
const int buttonPin = 2;       // Connect button here (and to GND)
const int transistorPin = 13;  // Connect 1k Resistor -> Transistor Base here
const int pulseDuration = 1000;// How long to hold the "Short" (1 second)

// --- STATE VARIABLES ---
int buttonState;             // Current reading from the pin
int lastButtonState = HIGH;  // Previous reading (assume HIGH/Unpressed at start)

// --- TIMING VARIABLES (Debounce) ---
unsigned long lastDebounceTime = 0;  
unsigned long debounceDelay = 50;    // 50ms wait to ignore signal noise

void setup() {
  // 1. Setup Input (Button)
  // INPUT_PULLUP means the pin is HIGH (5V) by default. 
  // Connecting it to GND (pressing button) makes it LOW.
  pinMode(buttonPin, INPUT_PULLUP);

  // 2. Setup Output (Transistor)
  pinMode(transistorPin, OUTPUT);
  digitalWrite(transistorPin, LOW); // Ensure transistor is OFF at startup
  
  // Optional: Serial for debugging (not required for functionality)
  Serial.begin(9600);
  Serial.println("Standalone Mode Ready.");
}

void loop() {
  // Read the current state of the button
  int reading = digitalRead(buttonPin);

  // Check if the button state has changed (e.g., Unpressed -> Pressed)
  if (reading != lastButtonState) {
    // Reset the debounce timer whenever the state changes
    lastDebounceTime = millis();
  }

  // Only check the button status if enough time has passed 
  // (This filters out the mechanical "bouncing" of the switch contacts)
  if ((millis() - lastDebounceTime) > debounceDelay) {
    
    // Check if the stable state is LOW (Pressed)
    // AND check if we haven't already fired for this specific press
    // (We use a logic check here, or simpler: just check if reading is LOW)
    
    // Ideally, we want to trigger ONLY when the button goes from HIGH to LOW
    if (reading == LOW && buttonState == HIGH) { 
        Serial.println("Button Pressed -> Firing Transistor");
        triggerTransistor();
    }
    
    // Update the official "stable" state
    buttonState = reading;
  }

  // Save the reading for the next loop iteration
  lastButtonState = reading;
}

// --- ACTION FUNCTION ---
void triggerTransistor() {
  // 1. Turn Transistor ON (Closes circuit to GND)
  digitalWrite(transistorPin, HIGH);
  
  // 2. Hold it for the duration
  // Note: 'delay' pauses the code. If you need to detect button presses
  // WHILE the transistor is firing, you would need 'millis()' here instead.
  // For now, blocking is safer to prevent rapid-fire triggering.
  delay(pulseDuration);
  
  // 3. Turn Transistor OFF (Opens circuit)
  digitalWrite(transistorPin, LOW);
}
