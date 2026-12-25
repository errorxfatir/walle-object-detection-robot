// TEST 1 - SERVO
// Find the angle where the ultrasonic sensor points STRAIGHT AHEAD.
//
// 1. Open the Serial Monitor (9600 baud).
// 2. Type an angle from 0 to 180 and press Enter. The servo moves there.
// 3. When the sensor looks straight ahead, that number is your "centre".
//    Put it into the main program (const int centre = ...;).
//
// Shortcuts:  c = centre    l = look left    r = look right
// (they use the two numbers below, so you can check your left/right sweep)

#include <Servo.h>
Servo myservo;

const int servoPin = 8;
const int centre = 65;   // change to the angle you found
const int sweep  = 60;   // how far the main program looks left and right

void moveTo(int angle) {
  myservo.write(angle);
  Serial.print(F("Servo moved to "));
  Serial.print(angle);
  Serial.println(F(" degrees"));
}

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(200);
  myservo.attach(servoPin);
  myservo.write(90);
  Serial.println(F("SERVO TEST - servo is at 90 degrees"));
  Serial.println(F("Type an angle (0-180) and press Enter."));
  Serial.println(F("Or type c (centre), l (left), r (right)."));
}

void loop() {
  if (!Serial.available()) return;

  String text = Serial.readStringUntil('\n');
  text.trim();
  if (text.length() == 0) return;

  if (text.equalsIgnoreCase("c")) { moveTo(centre); return; }
  if (text.equalsIgnoreCase("l")) { moveTo(centre + sweep); return; }
  if (text.equalsIgnoreCase("r")) { moveTo(centre - sweep); return; }

  int angle = text.toInt();
  if ((angle == 0 && text != "0") || angle < 0 || angle > 180) {
    Serial.println(F("Please type a number from 0 to 180."));
    return;
  }
  moveTo(angle);
}
