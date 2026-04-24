#include <VirtualWire.h>

const int transmitPin = 12;

const int joyX   = A0;   
const int joyY   = A1;   
const int joySW  = 2;    

const int deadZone = 150;

void setup() {
  Serial.begin(9600);

  pinMode(joySW, INPUT_PULLUP);

  vw_set_tx_pin(transmitPin);
  vw_setup(2000);
}

void sendChar(char c) {
  uint8_t msg[1] = { (uint8_t)c };
  vw_send(msg, 1);
  vw_wait_tx();
  Serial.print("Sent: ");
  Serial.println(c);
}

void sendNumber() {
  const char* num = "76";
  vw_send((uint8_t*)num, 2);
  vw_wait_tx();
  Serial.println("Sent: 76");
}

void loop() {
  int x = analogRead(joyX);
  int y = analogRead(joyY);

  // Offset so centre = 0
  int dx = x - 512;
  int dy = y - 512;

  // Boost button takes priority over joystick position
  if (digitalRead(joySW) == LOW) {
    sendChar('K');                              // Boost

  // Forward — joystick pushed up (dy strongly negative)
  } else if (dy < -deadZone && abs(dy) > abs(dx)) {
    sendChar('F');

  // Backward — joystick pushed down (dy strongly positive)
  } else if (dy > deadZone && abs(dy) > abs(dx)) {
    sendChar('B');

  } else if (dx < -deadZone && abs(dx) >= abs(dy)) {
    sendChar('L');

  } else if (dx > deadZone && abs(dx) >= abs(dy)) {
    sendChar('R');

  } else {
    sendChar('S');
  }

  delay(50);
}
