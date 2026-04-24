#include <Adafruit_MotorShield.h>
#include <VirtualWire.h>
#include <Wire.h>

Adafruit_MotorShield MS = Adafruit_MotorShield();
Adafruit_DCMotor *Motor1 = MS.getMotor(1);
Adafruit_DCMotor *Motor2 = MS.getMotor(2);
Adafruit_DCMotor *Motor3 = MS.getMotor(3);
Adafruit_DCMotor *Motor4 = MS.getMotor(4);

const int receivePin = 7;

const int myID = 76;

const int normalSpeed = 150;
const int turnSpeed   = 200;
const int boostSpeed  = 200;

void stopMotors() {
  Motor1->setSpeed(0);
  Motor2->setSpeed(0);
  Motor3->setSpeed(0);
  Motor4->setSpeed(0);
  Motor1->run(RELEASE);
  Motor2->run(RELEASE);
  Motor3->run(RELEASE);
  Motor4->run(RELEASE);
}

void setAllSpeed(int s) {
  Motor1->setSpeed(s);
  Motor2->setSpeed(s);
  Motor3->setSpeed(s);
  Motor4->setSpeed(s);
}

void setup() {
  Serial.begin(9600);

  MS.begin();
  stopMotors();

  vw_set_rx_pin(receivePin);
  vw_setup(1000);  
  vw_rx_start();
}

void loop() {
  uint8_t bericht[VW_MAX_MESSAGE_LEN];
  uint8_t bericht_lengte = VW_MAX_MESSAGE_LEN;

  if (vw_get_message(bericht, &bericht_lengte)) {
    char msgStr[VW_MAX_MESSAGE_LEN + 1];
    memcpy(msgStr, bericht, bericht_lengte);
    msgStr[bericht_lengte] = '\0';

    if (bericht_lengte < 3 || !isdigit(msgStr[0]) || !isdigit(msgStr[1])) {
      return;  
    }

    int receivedID = (msgStr[0] - '0') * 10 + (msgStr[1] - '0');
    if (receivedID != myID) {
      return; 
    }

    char cmd = msgStr[2]; 

    if (cmd == 'F') {
      setAllSpeed(normalSpeed);
      Motor1->run(FORWARD);
      Motor2->run(FORWARD);
      Motor3->run(FORWARD);
      Motor4->run(FORWARD);

    } else if (cmd == 'B') {
      setAllSpeed(normalSpeed);
      Motor1->run(BACKWARD);
      Motor2->run(BACKWARD);
      Motor3->run(BACKWARD);
      Motor4->run(BACKWARD);

    } else if (cmd == 'L') {
      Motor1->setSpeed(normalSpeed);
      Motor2->setSpeed(normalSpeed);
      Motor3->setSpeed(turnSpeed);
      Motor4->setSpeed(turnSpeed);
      Motor1->run(BACKWARD);
      Motor2->run(BACKWARD);
      Motor3->run(FORWARD);
      Motor4->run(FORWARD);

    } else if (cmd == 'R') {
      Motor1->setSpeed(turnSpeed);
      Motor2->setSpeed(turnSpeed);
      Motor3->setSpeed(normalSpeed);
      Motor4->setSpeed(normalSpeed);
      Motor1->run(FORWARD);
      Motor2->run(FORWARD);
      Motor3->run(BACKWARD);
      Motor4->run(BACKWARD);

    } else if (cmd == 'K') {
      setAllSpeed(boostSpeed);
      Motor1->run(FORWARD);
      Motor2->run(FORWARD);
      Motor3->run(FORWARD);
      Motor4->run(FORWARD);

    } else if (cmd == 'S') {
      stopMotors();
    }
  }
}
