// TEST 2 - ULTRASONIC SENSOR (HC-SR04)
// Finds out what is wrong with the sensor and tells you what to fix.
// Use USB only (battery switch OFF) and open the Serial Monitor at 9600.
// Pick up the car and hold your hand 10-20 cm in front of the sensor eyes.

const int trig = 7;
const int echo = 4;

// motor driver pins: held LOW so the wheels never move during this test
const int enbA = 3;
const int in1 = 5;
const int in2 = 6;
const int in3 = 9;
const int in4 = 10;
const int enbB = 11;

// Sends one ping on trigPin and times the answer on echoPin.
// Returns the pulse length in microseconds. 0 means nothing came back.
unsigned long ping(int trigPin, int echoPin)
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  return pulseIn(echoPin, HIGH, 300000);   // waits up to 300 ms
}

void printResult(unsigned long t)
{
  if (t == 0) Serial.println(F("   no pulse"));
  else if (t > 25000) Serial.println(F("   long pulse = sensor is alive, nothing in range"));
  else
  {
    Serial.print(F("   "));
    Serial.print(t / 58);
    Serial.println(F(" cm"));
  }
}

// Sends 3 pings and returns how many got an answer.
int tryPings(int trigPin, int echoPin)
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  digitalWrite(trigPin, LOW);
  int good = 0;
  for (int n = 0; n < 3; n++)
  {
    unsigned long t = ping(trigPin, echoPin);
    printResult(t);
    if (t > 0) good++;
    delay(100);
  }
  pinMode(trigPin, INPUT);
  pinMode(echoPin, INPUT);
  return good;
}

void setup()
{
  Serial.begin(9600);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enbA, OUTPUT);
  pinMode(enbB, OUTPUT);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  digitalWrite(enbA, LOW);
  digitalWrite(enbB, LOW);
  delay(1000);
}

void loop()
{
  Serial.println(F("---------- SENSOR TEST ----------"));

  // 1. Is the Echo wire connected to pin 4?
  pinMode(echo, INPUT_PULLUP);
  delay(10);
  bool idleHigh = digitalRead(echo);
  pinMode(echo, INPUT);
  if (idleHigh) Serial.println(F("1. Echo pin (4) reads HIGH at rest: the Echo wire may be loose or not on pin 4"));
  else Serial.println(F("1. Echo pin (4) reads LOW at rest: something is connected (normal)"));

  // 2. Normal wiring: Trig on pin 7, Echo on pin 4
  Serial.println(F("2. Pinging with Trig on pin 7 and Echo on pin 4:"));
  int normal = tryPings(trig, echo);

  // 3. Only if step 2 failed: try with the two pins swapped
  int swapped = 0;
  if (normal == 0)
  {
    Serial.println(F("3. No answer, so trying with the two pins swapped:"));
    swapped = tryPings(echo, trig);
  }

  // Result
  if (normal > 0)
  {
    Serial.println(F("RESULT: GOOD - the sensor works and is wired correctly."));
    Serial.println(F("Live readings - move your hand in front of it:"));
    pinMode(trig, OUTPUT);
    pinMode(echo, INPUT);
    for (int n = 0; n < 10; n++)
    {
      printResult(ping(trig, echo));
      delay(300);
    }
  }
  else if (swapped > 0)
  {
    Serial.println(F("RESULT: Trig and Echo are SWAPPED."));
    Serial.println(F("The sensor's Trig wire is on pin 4 and its Echo wire is on pin 7."));
    Serial.println(F("Swap them: Trig -> pin 7, Echo -> pin 4."));
  }
  else
  {
    Serial.println(F("RESULT: NO RESPONSE from the sensor. Check in this order:"));
    Serial.println(F(" - VCC wire on 5V and GND wire on GND (match the names printed on the sensor)"));
    Serial.println(F(" - Trig wire pushed firmly into pin 7"));
    Serial.println(F(" - Echo wire pushed firmly into pin 4"));
    Serial.println(F(" - try different jumper wires"));
    Serial.println(F(" - if all of that is right, the sensor itself may be faulty"));
    if (idleHigh) Serial.println(F("Step 1 also pointed at the Echo wire."));
  }

  // put the pins back to normal for the next round
  pinMode(trig, OUTPUT);
  digitalWrite(trig, LOW);
  pinMode(echo, INPUT);
  Serial.println();
  delay(3000);
}
