// ------------------------------------------------------------
// BeoLink 7000 - PWM Debug
// Frequency: 10 Hz (100 ms period)
// Duty cycle: 25%
// ------------------------------------------------------------

#include <Arduino.h>

// ----------------------- Configuration ----------------------
constexpr int pwmPin = PD5;               // PWM output pin. Test with LED_BUILTIN
constexpr long pwmPeriod = 100;           // PWM period in ms (10 Hz)
constexpr int dutyCycle = 25;             // Duty cycle in % (LED ON time)

// ----------------------- State Variables -------------------
int pwmState = LOW;                   // Current output state
unsigned long nextToggleMillis = 0;   // Timestamp for next toggle
long interval = 0;                    // Duration until next toggle

// ----------------------- Setup -----------------------------
void setup() {
  Serial.begin(115200);
  while (!Serial) {
    ; // Wait for Serial to initialize (USB boards)
  }

  Serial.println(F("=== BeoLink 7000 PWM Debug ==="));
  Serial.print(F("Output pin: "));
  Serial.println(pwmPin);
  Serial.print(F("Frequency: "));
  Serial.print(1000.0 / pwmPeriod);
  Serial.println(F(" Hz"));
  Serial.print(F("Duty cycle: "));
  Serial.print(dutyCycle);
  Serial.println(F("%"));
  Serial.println(F("=============================="));

  // Configure PWM output pin
  pinMode(pwmPin, OUTPUT);
  digitalWrite(pwmPin, pwmState);
}

// ----------------------- Main Loop -------------------------
void loop() {
  unsigned long currentMillis = millis();

  // Check if it's time to toggle the output
  if ((signed long)(currentMillis - nextToggleMillis) >= 0) {
    // Toggle PWM state and calculate interval
    if (pwmState == LOW) {
      pwmState = HIGH;
      interval = (dutyCycle * pwmPeriod) / 100;  // ON time
    } else {
      pwmState = LOW;
      interval = pwmPeriod - ((dutyCycle * pwmPeriod) / 100);  // OFF time
    }

    // Schedule next toggle without accumulating drift
    nextToggleMillis += interval;

    // Apply the new state to the pin
    digitalWrite(pwmPin, pwmState);
  }
}
