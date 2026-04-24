// VirtualWire bibliotheek
#include <VirtualWire.h>

// Pins
const int transmitPin = 12;  // SIG-poort van de transmitter
const int joyX        = A0;  // Horizontale as van de joystick (links/rechts)
const int joyY        = A1;  // Verticale as van de joystick (voor/achter)
const int joyBtn      = 2;   // Drukknop van de joystick (boost toggle)

// Uniek ID van deze transmitter/receiver combinatie
const int myID = 76;

// Drempelwaarde voor de joystick
const int threshold = 200;

// Gekalibreerde middenwaarden (ingesteld bij opstarten)
int centerX = 512;
int centerY = 512;

// Boost toggle staat
bool boosted = false;
bool lastBtnState = HIGH;  // INPUT_PULLUP dus HIGH = los, LOW = ingedrukt

void setup() {
  Serial.begin(9600);

  pinMode(joyBtn, INPUT_PULLUP);

  // Kalibreer het midden van de joystick bij opstarten
  // Zorg dat de joystick los is tijdens het opstarten!
  centerX = analogRead(joyX);
  centerY = analogRead(joyY);

  vw_set_tx_pin(transmitPin);
  vw_setup(1000);  // 1000 bps — moet overeenkomen met de receiver!
}

// Verstuurt het ID + commando als één bericht, bv. "76F"
void sendChar(char c) {
  char msg[5];
  snprintf(msg, sizeof(msg), "%d%c", myID, c);  // bv. "76F"
  vw_send((uint8_t*)msg, strlen(msg));
  vw_wait_tx();
}

void loop() {
  // Detecteer een klik op de joystick knop (alleen op het moment van indrukken)
  bool btnState = digitalRead(joyBtn);
  if (btnState == LOW && lastBtnState == HIGH) {
    boosted = !boosted;  // Toggle tussen normaal en boost
    delay(50);           // Debounce — voorkomt meerdere toggles bij één klik
  }
  lastBtnState = btnState;

  // Stuur de huidige boostmodus naar de receiver
  if (boosted) {
    sendChar('K');  // Boost modus actief — receiver rijdt op 200
  } else {
    // Normale joystick richting
    int x = analogRead(joyX);
    int y = analogRead(joyY);

    int dx = x - centerX;
    int dy = y - centerY;

    if (abs(dy) >= abs(dx)) {
      if (dy > threshold) {
        sendChar('F');  // Vooruit
      } else if (dy < -threshold) {
        sendChar('B');  // Achteruit
      } else {
        sendChar('S');  // Stop
      }
    } else {
      if (dx > threshold) {
        sendChar('R');  // Rechts
      } else if (dx < -threshold) {
        sendChar('L');  // Links
      } else {
        sendChar('S');  // Stop
      }
    }
  }

  delay(20);
}
