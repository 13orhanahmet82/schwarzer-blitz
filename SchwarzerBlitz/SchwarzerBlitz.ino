// Schwarzer Blitz – LED-Lauflicht am Arduino Uno
const unsigned long stepMs = 100;

void setup() {
  for (int pin = 2; pin <= 9; pin++) {
    pinMode(pin, OUTPUT);
  }
}

void loop() {
  // Hinweg mit beiden Endpunkten.
  for (int pin = 2; pin <= 9; pin++) {
    digitalWrite(pin, HIGH);
    delay(stepMs);
    digitalWrite(pin, LOW);
  }

  // D9 war gerade an. D2 folgt beim Neustart von loop().
  for (int pin = 8; pin >= 3; pin--) {
    digitalWrite(pin, HIGH);
    delay(stepMs);
    digitalWrite(pin, LOW);
  }
}
