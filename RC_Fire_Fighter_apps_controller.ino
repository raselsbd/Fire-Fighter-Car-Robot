
/*This code copyright owner only RoboBaba IOT Sollution . You can use this but not buisness project. 
Facebook: facebook.com/profile.php?id=61570748120388
E-mail:robobaba.iot.official@gmail.com
Youtube: https://youtube.com/@robobabaiotsolutions?si=xhFloDIp5MchiyyG
*/

#include <SoftwareSerial.h>
#include <Servo.h>

// Arduino UNO + HC-05 + L298N mapping
// HC-05 TX -> D9 (UNO RX), HC-05 RX <- D10 (UNO TX via divider)
SoftwareSerial BTSerial(9, 10);
Servo panServo;
Servo tiltServo;

// L298N motor pins (UNO)
const int IN1 = 3;
const int IN2 = 4;
const int IN3 = 7;
const int IN4 = 8;
const int ENA = 5;   // PWM
const int ENB = 6;  // PWM

// Fire-fighter accessory pins
const int frontLedPin = 13; // j/i
const int backLedPin = 12;  // k/i
const int pumpPin = 11; // X1 -> M/m
const int panPin = A1;  // X2 -> PAN:x
const int tiltPin = A2; // X3 -> TILT:y

int speedValue = 200;

void setup() {
  BTSerial.begin(9600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(frontLedPin, OUTPUT);
  pinMode(backLedPin, OUTPUT);
  pinMode(pumpPin, OUTPUT);
  panServo.attach(panPin);
  tiltServo.attach(tiltPin);
  digitalWrite(frontLedPin, LOW);
  digitalWrite(backLedPin, LOW);
  panServo.write(90);
  tiltServo.write(90);

  stopMotors();
}

void loop() {
  if (!BTSerial.available()) return;

  String cmd = BTSerial.readStringUntil('\n');
  cmd.trim();

  if (cmd == "j") {
    digitalWrite(frontLedPin, HIGH);
    digitalWrite(backLedPin, LOW);
  }
  else if (cmd == "k") {
    digitalWrite(frontLedPin, LOW);
    digitalWrite(backLedPin, HIGH);
  }
  else if (cmd == "i") {
    digitalWrite(frontLedPin, LOW);
    digitalWrite(backLedPin, LOW);
  }
  else if (cmd == "M") digitalWrite(pumpPin, HIGH);
  else if (cmd == "m") digitalWrite(pumpPin, LOW);
  else if (cmd.startsWith("PAN:")) panServo.write(constrain(cmd.substring(4).toInt(), 0, 180));
  else if (cmd.startsWith("TILT:")) tiltServo.write(constrain(cmd.substring(5).toInt(), 0, 180));
  else if (isSpeedKey(cmd)) {
    speedValue = speedFromKey(cmd.charAt(0));
  }
  else if (cmd == "F") moveForward();
  else if (cmd == "B") moveBackward();
  else if (cmd == "L") turnLeft();
  else if (cmd == "R") turnRight();
  else if (cmd == "S") stopMotors();
}

bool isSpeedKey(const String& cmd) {
  if (cmd.length() != 1) return false;
  const char c = cmd.charAt(0);
  return (c >= '0' && c <= '9') || c == 'q';
}

int speedFromKey(char key) {
  switch (key) {
    case '0': return 0;
    case '1': return 26;
    case '2': return 51;
    case '3': return 77;
    case '4': return 102;
    case '5': return 128;
    case '6': return 153;
    case '7': return 179;
    case '8': return 204;
    case '9': return 230;
    case 'q': return 255;
    default: return speedValue;
  }
}

void setMotorSpeed(int value) {
  analogWrite(ENA, value);
  analogWrite(ENB, value);
}

void moveForward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  setMotorSpeed(speedValue);
}

void moveBackward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  setMotorSpeed(speedValue);
}

void turnLeft() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  setMotorSpeed(speedValue);
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  setMotorSpeed(speedValue);
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  setMotorSpeed(0);
}