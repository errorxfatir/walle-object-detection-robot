// TEST 3 - MOTORS
// Spins each wheel on its own, then both together.
// PUT THE CAR ON A BOX so the wheels spin in the air.
// Run it on battery power (switch ON). After it starts, wait 3 seconds.
//
// What you should see, in this order:
//   1. LEFT wheel forward      (the wheel on the car's left, front = sensor side)
//   2. RIGHT wheel forward
//   3. BOTH forward
//   4. BOTH backward
//   5. Spin RIGHT   (left wheel forward, right wheel backward)
//   6. Spin LEFT
//
// Wheel turns the wrong way?        Swap that motor's two wires on the driver.
// Wrong wheel moves in step 1 or 2? Swap the left and right motors' wires.

const int enbA = 3, in1 = 5, in2 = 6;     // motor A = LEFT  motor (OUT1/OUT2)
const int in3 = 9, in4 = 10, enbB = 11;   // motor B = RIGHT motor (OUT3/OUT4)

void drive(int a, int b, int c, int d) {
  digitalWrite(in1, a);
  digitalWrite(in2, b);
  digitalWrite(in3, c);
  digitalWrite(in4, d);
  digitalWrite(enbA, HIGH);
  digitalWrite(enbB, HIGH);
}

void brake() { drive(1, 1, 1, 1); }

void run(const __FlashStringHelper *name, int a, int b, int c, int d) {
  Serial.println(name);
  drive(a, b, c, d);
  delay(2000);
  brake();
  delay(1000);
}

void setup() {
  Serial.begin(9600);
  int pins[] = {enbA, in1, in2, in3, in4, enbB};
  for (int i = 0; i < 6; i++) pinMode(pins[i], OUTPUT);
  brake();
  Serial.println(F("MOTOR TEST - starting in 3 seconds"));
  delay(3000);
}

void loop() {
  run(F("1. LEFT wheel forward"),  0, 1, 0, 0);
  run(F("2. RIGHT wheel forward"), 0, 0, 0, 1);
  run(F("3. BOTH forward"),        0, 1, 0, 1);
  run(F("4. BOTH backward"),       1, 0, 1, 0);
  run(F("5. Spin RIGHT"),          0, 1, 1, 0);
  run(F("6. Spin LEFT"),           1, 0, 0, 1);
  Serial.println(F("--- test finished, repeating in 5 seconds ---"));
  delay(5000);
}
