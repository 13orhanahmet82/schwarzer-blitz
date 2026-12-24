# Schwarzer Blitz

Ein roter Lichtpunkt wandert über acht LEDs und wechselt an beiden Enden die Richtung. Für dieses Lauflicht habe ich einen **Arduino Uno** und zwei einfache `for`-Schleifen verwendet.

![Simulation des Lauflichts von D2 bis D9 und wieder zurück, mit 100 ms pro Schritt](docs/lauflicht.gif)

[Arduino-Sketch](SchwarzerBlitz/SchwarzerBlitz.ino) · [Schaltplan](docs/schaltung.svg) · [Test der Schaltfolge](tests/lauflicht.cpp)

## Foto des Aufbaus

![Der aufgebaute Arduino Uno mit Steckbrett und leuchtender LED](docs/aufbau.jpeg)

## Video des Aufbaus



https://github.com/user-attachments/assets/9bcc0494-e642-47d9-b91c-f5ad0c2ee2ee



## Aufbau

Für den Nachbau brauchst du einen Arduino Uno, ein USB-Datenkabel, ein Steckbrett, acht rote Standard-LEDs, acht passende Vorwiderstände (z. B. je 220 Ω) und Steckbrücken.

![Acht parallele Zweige von D2 bis D9, jeweils mit eigenem Vorwiderstand und LED zur gemeinsamen Masse](docs/schaltung.svg)

1. Trenne den Arduino vor dem Verdrahten von der Stromversorgung.
2. Verbinde **D2** über **R1** mit der Anode (A, langes Bein) der ersten LED. Schließe die übrigen LEDs der Reihe nach an **D3 bis D9** an. Jede LED bekommt einen eigenen Vorwiderstand.
3. Stecke alle Kathoden (K, kurzes Bein) in dieselbe durchgehende Minusleiste. Verbinde diese Leiste mit **GND** am Uno. Bei einer geteilten Leiste musst du die beiden benutzten Abschnitte mit einer Steckbrücke verbinden.

| LED | L1 | L2 | L3 | L4 | L5 | L6 | L7 | L8 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Uno | D2 | D3 | D4 | D5 | D6 | D7 | D8 | D9 |

Öffne [SchwarzerBlitz.ino](SchwarzerBlitz/SchwarzerBlitz.ino) in der Arduino IDE. Schließe den Uno per USB an, wähle unter **Werkzeuge** das Board **Arduino Uno** und den zugehörigen Port aus und klicke auf **Hochladen**. Das Lauflicht startet automatisch. Zusätzliche Bibliotheken sind nicht nötig.

## Warum endet der Rückweg bei D3?

Auf dem Hinweg leuchten **D2 bis D9** nacheinander. Der Rückweg beginnt bei **D8**, weil D9 gerade geleuchtet hat. Nach **D3** startet `loop()` wieder bei D2. So leuchten die beiden äußeren LEDs genauso lange wie alle anderen.

Ein Durchlauf hat 8 Schritte auf dem Hinweg und 6 auf dem Rückweg. Mit `stepMs = 100` dauert er ungefähr **1,4 Sekunden**. Für ein langsameres Lauflicht kannst du den Wert zum Beispiel auf `200` erhöhen.

## Was ich beim Aufbau gelernt habe

- **Flüssige Bewegung.** In meiner ersten Version stand auch nach `digitalWrite(pin, LOW)` ein `delay(100)`. Dadurch war die ganze Reihe zwischen zwei LEDs für 100 ms dunkel. Ohne diese zweite Pause wirkt die Bewegung gleichmäßiger.
- **Upload.** Beim ersten Versuch mit D0 und D1 erschien `programmer is not responding`. Diese Pins dienen am Uno auch als RX und TX. Angeschlossene Bauteile können die Übertragung stören. Deshalb bleiben beide Pins jetzt frei. [Arduino-Hinweise zum Upload](https://support.arduino.cc/hc/en-us/articles/4401874331410--Error-avrdude-when-uploading)
- **Gemeinsame Masse.** Die Plus- und Minusleisten am Steckbrett sind getrennt. Entscheidend ist, dass das GND-Kabel und die Kathoden elektrisch miteinander verbunden sind.

## Schaltfolge ohne Arduino testen

Der [C++-Test](tests/lauflicht.cpp) führt den Sketch mit simulierten Arduino-Funktionen aus. Er prüft zwei Durchläufe, die Reihenfolge der Pins, die Leuchtdauer und mögliche Überschneidungen oder zusätzliche Pausen. Die Verdrahtung lässt sich damit nicht prüfen.

Im Projektverzeichnis mit einem C++-Compiler ausführen (Linux oder macOS mit g++):

```sh
g++ -std=c++11 -Wall -Wextra tests/lauflicht.cpp -o /tmp/lauflicht-test
/tmp/lauflicht-test
```
