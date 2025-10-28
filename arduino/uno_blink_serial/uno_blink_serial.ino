// Arduino UNO sketch scaffold for eye-blink serial output
// Replace the input and detection logic with your own sensors/algorithm.

const int sensorPin = A0;            // Adjust to your sensor pin
const int thresholdActivate = 600;    // Example threshold values
const int thresholdSelect = 750;      // Example higher threshold

unsigned long lastEventMs = 0;
const unsigned long debounceMs = 250; // Debounce window for spurious triggers

// Menu index state for demo; update this from your logic
uint8_t currentIndex = 1;             // 1..N mapping to UI options
const uint8_t maxIndex = 6;           // Match web UI options length

void setup() {
  Serial.begin(115200);
  while (!Serial) { /* wait for serial on native USB boards; UNO will continue */ }

  // Optional: send initial activate signal '0' to turn menu on
  Serial.println("0");
}

void loop() {
  int value = analogRead(sensorPin);
  unsigned long now = millis();

  // Example: simple mapping for testing
  // - If value crosses thresholdActivate, cycle selection (S,<index>)
  // - If value crosses thresholdSelect, send activation (A,<index>)
  if (now - lastEventMs > debounceMs) {
    if (value > thresholdSelect) {
      // Activate current selection -> send '3'
      Serial.println(3);
      lastEventMs = now;
    } else if (value > thresholdActivate) {
      // Change selection index -> send '2'
      currentIndex++;
      if (currentIndex > maxIndex) currentIndex = 1;
      Serial.println(2);
      lastEventMs = now;
    }
  }

  // Example timeout logic (send 127 to close menu) after inactivity
  // Replace or remove as needed for your application.
  static unsigned long lastActivityMs = 0;
  if (value > thresholdActivate) {
    lastActivityMs = now;
  }
  if (now - lastActivityMs > 15000UL) { // 15s inactivity
    Serial.println("127");
    lastActivityMs = now; // prevent spamming
  }

  delay(10);
}


