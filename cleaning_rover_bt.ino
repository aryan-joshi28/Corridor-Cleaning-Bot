#include <Servo.h>
#include <SoftwareSerial.h>

const int IN1 = 5, IN2 = 6, IN3 = 9, IN4 = 10;
const int TRIG_PIN = 11, ECHO_PIN = 12, SERVO_PIN = 3;
const int SAFE_DISTANCE_CM = 25;

SoftwareSerial bt(2, 4);   // HC-05 TX goes to pin 2
Servo scanServo;
char mode = 'S';           // starts stopped

void setup() {
  Serial.begin(9600);
  bt.begin(9600);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  scanServo.attach(SERVO_PIN);
  scanServo.write(30);
  stopBot();
}

void loop() {
  while (bt.available()) {
    char c = toupper(bt.read());
    Serial.println(c);
    if (c == 'F' || c == 'B' || c == 'L' || c == 'R' || c == 'S')
      mode = c;
  }

  // object ahead while going forward: stop and wait
  if (mode == 'F' && distanceCm() < SAFE_DISTANCE_CM) mode = 'S';

  if (mode == 'F') {
    drive(HIGH, LOW, HIGH, LOW);
    delay(50);
    stopBot();
    delay(18);
  }
  else if (mode == 'B') drive(LOW, HIGH, LOW, HIGH);
  else if (mode == 'L') drive(LOW, HIGH, HIGH, LOW);
  else if (mode == 'R') drive(HIGH, LOW, LOW, HIGH);
  else stopBot();
}

long distanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long t = pulseIn(ECHO_PIN, HIGH, 30000);
  if (t == 0) return 999;
  return t * 0.034 / 2;
}

void drive(int a, int b, int c, int d) {
  digitalWrite(IN1, a);
  digitalWrite(IN2, b);
  digitalWrite(IN3, c);
  digitalWrite(IN4, d);
}

void stopBot() {
  drive(LOW, LOW, LOW, LOW);
}