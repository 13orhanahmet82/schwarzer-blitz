// Host-Test mit simulierten Arduino-Funktionen. Keine Hardware erforderlich.
#include <cassert>
#include <iostream>

constexpr int LOW = 0, HIGH = 1, OUTPUT = 1;
constexpr int sequence[] = {2, 3, 4, 5, 6, 7, 8, 9, 8, 7, 6, 5, 4, 3};
constexpr int steps = sizeof(sequence) / sizeof(sequence[0]);
bool configured[10] = {};
int active = -1;
int count = 0;
unsigned long elapsed = 0;

void pinMode(int pin, int mode) {
  assert(pin >= 2 && pin <= 9 && mode == OUTPUT);
  configured[pin] = true;
}

void digitalWrite(int pin, int state) {
  assert(pin >= 2 && pin <= 9 && configured[pin]);
  if (state == HIGH) {
    assert(active == -1 && pin == sequence[count % steps]);
    active = pin;
  } else {
    assert(state == LOW && pin == active && elapsed == 100);
    active = -1;
    elapsed = 0;
    count++;
  }
}

void delay(unsigned long ms) {
  assert(active != -1);  // Keine zusätzliche Pause zwischen zwei LEDs.
  elapsed += ms;
}

#include "../SchwarzerBlitz/SchwarzerBlitz.ino"

int main() {
  setup();
  for (int cycle = 1; cycle <= 2; cycle++) {
    loop();
    assert(count == cycle * steps && active == -1);
  }
  std::cout << "OK: 2 Durchlaeufe, 28 Schritte, je 100 ms.\n";
}
