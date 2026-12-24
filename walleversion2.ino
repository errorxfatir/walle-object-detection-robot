// Obstacle avoiding car: moves in short steps, brakes, then looks
#include <Servo.h>

Servo myservo;

const int trig = 7, echo = 4;
const int enbA = 3, in1 = 5, in2 = 6;
const int in3 = 9, in4 = 10, enbB = 11;
const int servoPin = 8;

// ---------- TUNE THESE ----------
const int stepTime    = 50;   // ms driven per forward step. Lower = slower car
const int limit       = 30;   // cm: obstacle distance
const int reverseTime = 300;  // ms backing up
const int turnTime    = 250;  // ms turning (about 90 degrees)
const int centre = 65;        // servo angle for straight ahead
const int sweep  = 60;        // how far it looks left and right
const bool testMotors = false; // true = only test forward, back, right, left
// --------------------------------

// a and b control one motor, c and d the other
void drive(int a, int b, int c, int d) {
  digitalWrite(in1, a);
  digitalWrite(in2, b);
  digitalWrite(in3, c);
  digitalWrite(in4, d);
  digitalWrite(enbA, HIGH);   // full power, so the motors never stall
  digitalWrite(enbB, HIGH);
}

void forward()   { drive(0, 1, 0, 1); }
void backward()  { drive(1, 0, 1, 0); }
void turnRight() { drive(0, 1, 1, 0); }
void turnLeft()  { drive(1, 0, 0, 1); }
void brake()     { drive(1, 1, 1, 1); }  // both inputs HIGH = quick stop

void moveFor(void (*move)(), int ms) {
  move();
  delay(ms);
  brake();
  delay(200);
}

int ping() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  unsigned long t = pulseIn(echo, HIGH, 25000);
  if (t == 0) return 400;      // no echo = nothing nearby
  return t / 58;               // microseconds to cm
}

// middle value of 3 readings, so one bad reading is ignored
int readDistance() {
  int a = ping(); delay(20);
  int b = ping(); delay(20);
  int c = ping();
  return max(min(a, b), min(max(a, b), c));
}

int look(int angle) {
  myservo.write(angle);
  delay(600);
  return readDistance();
}

void setup() {
  Serial.begin(9600);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  int pins[] = {enbA, in1, in2, in3, in4, enbB};
  for (int i = 0; i < 6; i++) pinMode(pins[i], OUTPUT);
  brake();
  myservo.attach(servoPin);
  myservo.write(centre);
  delay(2000);                 // time to put the car down
}

void loop() {
  if (testMotors) {
    Serial.println("Forward");  moveFor(forward, 500);   delay(1500);
    Serial.println("Backward"); moveFor(backward, 500);  delay(1500);
    Serial.println("Right");    moveFor(turnRight, 500); delay(1500);
    Serial.println("Left");     moveFor(turnLeft, 500);  delay(1500);
    return;
  }

  int front = readDistance();
  Serial.println(front);

  if (front > limit) {
    forward();
    delay(stepTime);
    brake();                   // stays braked while the next reading is taken
    return;
  }

  // Obstacle: stop, back away FIRST, then look around
  brake();
  delay(200);
  moveFor(backward, reverseTime);

  int left  = look(centre + sweep);
  int right = look(centre - sweep);
  myservo.write(centre);
  delay(400);

  if (left < limit && right < limit) {
    moveFor(turnRight, turnTime * 2);   // dead end: turn around
  } else if (right >= left) {
    moveFor(turnRight, turnTime);
  } else {
    moveFor(turnLeft, turnTime);
  }
}
