# Obstacle Avoiding Car (Arduino UNO)

**A two-wheel robot car that drives forward, stops before it hits something, looks left and right with an ultrasonic sensor on a servo, and turns toward the side with more room.**

<p align="center">
  <img src="docs/images/robot-hero.jpg" alt="The finished obstacle avoiding car" width="520">
</p>

![Board](https://img.shields.io/badge/board-Arduino%20UNO-00979D?logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/language-Arduino%20C%2B%2B-blue)
![Level](https://img.shields.io/badge/level-beginner%20friendly-brightgreen)

This repository has everything you need to build the same car: a parts list, a step-by-step build guide with a diagram for every step, exact wiring tables, the final code, a **separate test sketch for every part** (servo, sensor, motors) and a troubleshooting guide.

---

## Table of contents

- [What it does](#what-it-does)
- [Parts list](#1-parts-list)
- [Repository layout](#2-repository-layout)
- [Safety first](#3-safety-first)
- [Build guide](#4-build-guide)
   - [Step 1: Build the chassis](#step-1-build-the-chassis)
   - [Step 2: Place the electronics](#step-2-place-the-electronics)
   - [Step 3: Power and motors](#step-3-power-and-motors)
   - [Step 4: Motor driver to Arduino](#step-4-motor-driver-to-arduino)
   - [Step 5: Upload code to the Arduino](#step-5-upload-code-to-the-arduino)
   - [Step 6: Servo and sensor](#step-6-servo-and-sensor)
   - [Step 7: Test every part](#step-7-test-every-part)
   - [Step 8: Upload the main program and drive](#step-8-upload-the-main-program-and-drive)
- [Complete wiring reference](#5-complete-wiring-reference)
- [Why the servo uses 65° and 60° (and how to change it)](#6-why-the-servo-uses-65-and-60-and-how-to-change-it)
- [Tuning the behaviour](#7-tuning-the-behaviour)
- [Troubleshooting](#8-troubleshooting)
- [Ideas to extend the project](#9-ideas-to-extend-the-project)
- [Credits](#credits)

---

## What it does

- Drives forward in **short steps** and brakes after each one.
- Measures the distance ahead with an **HC-SR04 ultrasonic sensor** (it takes 3 readings and uses the middle one, so a single bad reading is ignored).
- If something is closer than **30 cm**, it brakes, **backs up**, then turns the sensor **left** and **right** with a servo.
- It turns toward the side with **more free space**. If both sides are blocked it **turns around**.
- Prints the distance it measures to the Serial Monitor so you can see what it is seeing.

### How it works

<p align="center">
  <img src="docs/images/code-flowchart.svg" alt="Flowchart of the program" width="640">
</p>

**Why short steps?** The car drives for 50 ms, brakes, and measures again. Stopping between steps lets the sensor take a clean reading and lets the car stop almost instantly (both motor inputs are set HIGH, which acts as an electrical brake). The motors always run at full power, so they never stall at low speed; the average speed is set by how long each step lasts (`stepTime`).

---

## 1. Parts list

| # | Part | Qty | Notes |
|---|------|-----|-------|
| 1 | 2-wheel chassis kit | 1 | Chassis plate, 2 gear motors, 2 wheels, caster (ball) wheel, screws |
| 2 | Arduino UNO (or compatible) | 1 | Clones with a CH340 USB chip work fine |
| 3 | L298N motor driver module | 1 | The red board with the heat sink |
| 4 | HC-SR04 ultrasonic sensor | 1 | The "two eyes" distance sensor |
| 5 | Sensor bracket (frame) | 1 | Holds the HC-SR04 on the servo |
| 6 | SG90 micro servo | 1 | Comes with plastic arms (horns) and screws |
| 7 | 18650 Li-ion cells, 3.7 V | 2 | About 7.4 V together |
| 8 | 2-cell battery holder | 1 | With red and black wires |
| 9 | Power switch (rocker) | 1 | Goes in the red battery wire |
| 10 | Female-to-male jumper wires | 10 | 6 for the driver, 4 for the sensor |
| 11 | Male-to-male jumper wires | 5 | 3 for the servo, 2 for the driver power |

**Extras and tools:** double-sided tape, glue, a small screwdriver.
**Optional:** soldering iron and solder (for the switch and the motor wires), zip ties or tape to tidy the wires, a Li-ion battery charger.

---

## 2. Repository layout

```text
Obstacle-Avoiding-Car/
├── README.md
├── code/
│   ├── Obstacle_Avoiding_Car/
│   │   └── Obstacle_Avoiding_Car.ino      <- the main program
│   └── tests/
│       ├── Test_Servo/Test_Servo.ino      <- find the servo centre angle
│       ├── Test_Sensor/Test_Sensor.ino    <- diagnose the ultrasonic sensor
│       └── Test_Motors/Test_Motors.ino    <- check both wheels
└── docs/
    └── images/                            <- photos and diagrams used here
```

Each sketch sits in a folder with the same name, which is what the Arduino IDE expects.

---

## 3. Safety first

> [!WARNING]
> - **Batteries out while you wire.** Put them in last, with the power switch OFF.
> - Check the **+ and −** marks in the battery holder. Reversed batteries can destroy the driver.
> - Use good 18650 cells and a proper Li-ion charger. Never short the cells and never leave them charging unattended.
> - **Never connect the driver's 12V terminal to the Arduino.** Only its 5V terminal goes to the Arduino.
> - Test with the car **on a box** so the wheels spin in the air.

---

## 4. Build guide

### Step 1: Build the chassis

1. Fix the two gear motors under the chassis plate and push the wheels onto their shafts. Follow the instructions that came with your kit.
2. Fit the caster (ball) wheel at the **front**. The front of the car is the caster end, which is also where the sensor will go.
3. If the motors have no wires, attach two wires to each motor's metal tabs (soldering is best). The order doesn't matter: you can swap them later if a wheel turns the wrong way.

### Step 2: Place the electronics

<p align="center">
  <img src="docs/images/assembly-layout.svg" alt="Top view showing where each part goes on the chassis" width="640">
</p>

Use **double-sided tape** (glue works too) and press each part down firmly:

| Part | Where |
|------|-------|
| Servo + sensor | Very front, above the caster wheel (Step 6) |
| Arduino UNO | In front of the driver, with the USB socket easy to reach |
| L298N driver | Middle, between the two motors. Keep the heat sink uncovered |
| Battery holder | At the back |
| Power switch | Somewhere you can reach it, on the red battery wire |

Your finished car should look something like this:

<p align="center">
  <img src="docs/images/robot-side.jpg" alt="Side view of the finished car" width="460">
</p>

### Step 3: Power and motors

<p align="center">
  <img src="docs/images/wiring-power-motors.svg" alt="Wiring table for the battery, switch and motors" width="640">
</p>

How to use the blue **screw terminals**: loosen the screw, push in the bare wire (about 5 mm of metal), tighten, then give the wire a gentle tug.

1. **Battery red (+)** goes to the power switch, and the other side of the switch goes to the driver's **12V** screw.
2. **Battery black (−)** goes to the driver's **GND** screw.
3. **Left motor** goes to **OUT1 / OUT2** and **right motor** to **OUT3 / OUT4**. "Left" means your left hand when you stand behind the car and look toward the sensor.

<p align="center">
  <img src="docs/images/battery-switch.jpg" alt="Battery holder and power switch wired to the driver" width="380">
</p>

*Our battery holder and switch. The switch is wired into the red wire.*

The driver board has a few things you must get right:

<p align="center">
  <img src="docs/images/l298n-pins.svg" alt="The L298N board with its terminals and jumpers explained" width="640">
</p>

### Step 4: Motor driver to Arduino

<p align="center">
  <img src="docs/images/wiring-driver-arduino.svg" alt="Wiring table from the driver to the Arduino" width="640">
</p>

1. **Remove the two jumper caps** on ENA and ENB (badge 5 in the picture above).
2. Connect the six control wires. Use the pin on ENA / ENB that is in line with IN1–IN4, not the 5V pin beside it.
3. Connect the driver's **5V** terminal to an Arduino **5V** socket and the driver's **GND** terminal to an Arduino **GND** socket. This powers the Arduino from the battery, so you only need one battery pack. The small 5V jumper on the driver must stay ON.

Here is where those pins are on the Arduino:

<p align="center">
  <img src="docs/images/arduino-pins.svg" alt="The Arduino UNO with the pins used by this project highlighted" width="680">
</p>

> [!NOTE]
> Why ENA and ENB are wired to pins 3 and 11: the program sets them HIGH (full power), but pins 3 and 11 can also do PWM, so you can add speed control later without rewiring.

### Step 5: Upload code to the Arduino

We used the **Arduino Cloud web editor** (nothing to install except a small helper). The desktop Arduino IDE works the same way.

#### Option A: the web editor (what we used)

1. Go to **app.arduino.cc**, sign in (a free account is enough) and open the **Editor**.
2. Click **New Sketch**, delete the template code and **paste the code** from one of the `.ino` files in this repository.
3. Plug the Arduino into your computer with a **USB data cable**. The first time, the website asks you to install the **Arduino Cloud Agent**, a small helper that lets the page talk to your USB port. Follow its instructions.
4. At the top, choose your board. Clones are often shown as **"Unknown device found"**. Type `uno` in the search box and pick **Arduino Uno**:

<p align="center">
  <img src="docs/images/arduino-select-board.png" alt="Choosing Arduino Uno from the list" width="360">
</p>

5. Click the **Upload** arrow. Wait for the green "Success" / "Ok" message.
6. To see messages from the car, open **Serial Monitor** in the left menu and set the speed to **9600 baud**.

#### Option B: the Arduino IDE

1. Install the Arduino IDE. The **Servo** library is already included.
2. **File → Open** the `.ino` file (keep it inside the folder with the same name).
3. **Tools → Board → Arduino AVR Boards → Arduino Uno**, then **Tools → Port** and pick the new port.
4. Click **Upload**, then **Tools → Serial Monitor** at **9600 baud**.

> [!TIP]
> Clone boards use a **CH340** USB chip. If no port appears on a Windows PC, install the "CH340 driver" and try another USB cable (some cables only charge).

#### Which power source, when?

| Situation | USB | Battery switch | Driver 5V → Arduino 5V wire |
|-----------|-----|----------------|-----------------------------|
| Uploading code | Plugged in | **OFF** | **Unplugged** (safest) |
| Watching the Serial Monitor while servo / motors work | Plugged in | ON | **Unplugged** (USB powers the Arduino, the battery powers motors and servo) |
| Running on its own | Unplugged | ON | **Plugged in** |

Two 5V sources joined together can fight each other, which is why we separate them while the USB cable is in.

### Step 6: Servo and sensor

<p align="center">
  <img src="docs/images/servo-arm.jpg" alt="The servo with the arm and bracket fitted" width="380">
</p>

**6a. Mount the servo.** Fix the SG90 at the very front with its shaft pointing **up** (double-sided tape, glue, or screws through its side ears). In our car it sits on standoffs above the caster plate.

**6b. Wire the servo and the sensor.**

<p align="center">
  <img src="docs/images/wiring-sensor-servo.svg" alt="Wiring table for the sensor and the servo" width="640">
</p>

The servo's red wire goes to the **driver's 5V screw terminal** (the same terminal that feeds the Arduino), because your Arduino only has two 5V sockets.

**6c. Find the centre angle.** The servo can turn from 0° to 180°. You need to know which angle makes the sensor look **straight ahead**.

1. Upload [`Test_Servo`](code/tests/Test_Servo/Test_Servo.ino) and open the Serial Monitor.
2. Type an angle (for example `90`) and press Enter. The servo moves there.
3. Try other angles until the sensor points straight ahead. Write that number down: it is your **centre**.

```text
SERVO TEST - servo is at 90 degrees
Type an angle (0-180) and press Enter.
Or type c (centre), l (left), r (right).
65
Servo moved to 65 degrees
```

**6d. Fit the arm and the bracket.** Keep the servo powered at your centre angle while you press the arm onto the shaft, so the sensor ends up looking forward.

<p align="center">
  <img src="docs/images/servo-arm-fitting.svg" alt="How to fit the servo arm so the sensor faces forward" width="680">
</p>

> [!IMPORTANT]
> **Never twist the arm while it is on the shaft.** It can strip the servo's gears. Lift it straight off, turn it, and press it back on.

**6e. Fit the sensor.** Push the two "eyes" of the HC-SR04 through the bracket's openings from behind, with the **pins pointing down**. Then connect the four wires from the table above.

<p align="center">
  <img src="docs/images/sensor-bracket.jpg" alt="The HC-SR04 sensor sitting in its bracket" width="380">
</p>

*The pin names (Vcc, Trig, Echo, Gnd) are printed on the board next to the pins.*

Tie the loose wires back so they are **not in front of the sensor**, but leave enough slack for it to turn left and right.

### Step 7: Test every part

Do these three tests before running the main program. Each one tells you exactly what is wrong if something fails. Open the sketch, paste it into the editor, upload it and watch the Serial Monitor.

#### Test 1: the servo ([`Test_Servo`](code/tests/Test_Servo/Test_Servo.ino))

You already used it in Step 6. Type `c`, `l` and `r` to check the centre, left and right positions. **Left must look left**, and the servo must not buzz at either end. If left and right are swapped, see [Section 6](#6-why-the-servo-uses-65-and-60-and-how-to-change-it).

<details>
<summary>Show the Test_Servo code</summary>

```cpp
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
```

</details>

#### Test 2: the ultrasonic sensor ([`Test_Sensor`](code/tests/Test_Sensor/Test_Sensor.ino))

Use **USB only** (battery switch OFF). Pick up the car and hold your hand 10–20 cm in front of the sensor's eyes. The sketch tries the sensor in several ways and tells you the result:

```text
---------- SENSOR TEST ----------
1. Echo pin (4) reads LOW at rest: something is connected (normal)
2. Pinging with Trig on pin 7 and Echo on pin 4:
   23 cm
   23 cm
   24 cm
RESULT: GOOD - the sensor works and is wired correctly.
Live readings - move your hand in front of it:
   20 cm
   12 cm
```

| Result | What it means | Fix |
|--------|---------------|-----|
| **GOOD** | The sensor works | Nothing to do. |
| **Trig and Echo are SWAPPED** | The two signal wires are on the wrong pins | Trig to pin 7, Echo to pin 4. |
| **NO RESPONSE** | No power, a loose wire, or a faulty sensor | Check VCC to 5V and GND to GND, push every wire in firmly, try other jumper wires. If all is right, the sensor may be faulty. |
| A **long pulse** line | The sensor is alive but sees nothing within range | Hold your hand closer. |

<details>
<summary>Show the Test_Sensor code</summary>

```cpp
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
```

</details>

#### Test 3: the motors ([`Test_Motors`](code/tests/Test_Motors/Test_Motors.ino))

Put the car **on a box** and switch the battery on (USB unplugged, 5V wire plugged in). After 3 seconds the wheels run in this order, two seconds each:

1. LEFT wheel forward
2. RIGHT wheel forward
3. BOTH forward
4. BOTH backward
5. Spin RIGHT
6. Spin LEFT

| What you see | Fix |
|--------------|-----|
| A wheel turns the wrong way | Swap that motor's two wires on the driver. |
| The wrong wheel moves in step 1 or 2 | Swap the left and right motors' wires (OUT1/OUT2 with OUT3/OUT4). |
| Nothing moves | Check the battery, switch, 12V/GND wires and that the ENA/ENB caps are removed and wired. |
| One wheel never moves | Check that motor's two wires and its terminal screws. |

<details>
<summary>Show the Test_Motors code</summary>

```cpp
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
```

</details>

### Step 8: Upload the main program and drive

1. Open [`Obstacle_Avoiding_Car.ino`](code/Obstacle_Avoiding_Car/Obstacle_Avoiding_Car.ino).
2. Set `centre` to the angle you found in Step 6c and keep `sweep` at 60 (see [Section 6](#6-why-the-servo-uses-65-and-60-and-how-to-change-it)).
3. Upload it (battery OFF, 5V wire unplugged).
4. Unplug the USB, **plug the driver's 5V wire back in**, put the car on the floor and switch it on.
5. The servo moves to the centre and the car waits 2 seconds before it starts driving in short steps.

<p align="center">
  <img src="docs/images/robot-front.jpg" alt="Front view of the finished car" width="380">
</p>

Try it with a large, flat object such as a box or a book. The Serial Monitor shows the distance it measures, which makes tuning easy.

<details>
<summary>Show the main program</summary>

```cpp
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
```

</details>

---

## 5. Complete wiring reference

<p align="center">
  <img src="docs/images/system-overview.svg" alt="Block diagram of the whole system" width="720">
</p>

### Arduino pins

| Arduino pin | Connected to | Name in the code |
|-------------|--------------|------------------|
| 3 | L298N **ENA** | `enbA` |
| 5 | L298N **IN1** | `in1` |
| 6 | L298N **IN2** | `in2` |
| 9 | L298N **IN3** | `in3` |
| 10 | L298N **IN4** | `in4` |
| 11 | L298N **ENB** | `enbB` |
| 7 | HC-SR04 **Trig** | `trig` |
| 4 | HC-SR04 **Echo** | `echo` |
| 8 | Servo signal (orange / yellow) | `servoPin` |
| 5V (2 sockets) | Driver 5V terminal, sensor VCC | |
| GND (3 sockets) | Driver GND terminal, sensor GND, servo brown wire | |

### L298N terminals

| Terminal | Connected to |
|----------|--------------|
| 12V | Battery red (+), through the power switch |
| GND | Battery black (−) **and** a jumper to Arduino GND |
| 5V | A jumper to Arduino 5V **and** the servo's red wire |
| OUT1, OUT2 | Left motor |
| OUT3, OUT4 | Right motor |
| ENA, ENB | Jumper caps removed, wired to pins 3 and 11 |
| IN1–IN4 | Pins 5, 6, 9, 10 |

### Wires you need

| Type | Qty | Used for |
|------|-----|----------|
| Female-to-male jumper | 10 | 6 from the driver's control header, 4 from the sensor |
| Male-to-male jumper | 5 | 3 for the servo, 2 from the driver's 5V and GND terminals to the Arduino |
| Motor wires | 4 | 2 per motor |

---

## 6. Why the servo uses 65° and 60° (and how to change it)

<p align="center">
  <img src="docs/images/servo-angles.svg" alt="Dial showing the servo centre at 65 degrees and a sweep of 60 degrees each side" width="640">
</p>

Two numbers at the top of the program control where the sensor looks:

```cpp
const int centre = 65;   // servo angle for straight ahead
const int sweep  = 60;   // how far it looks left and right
```

**Why `centre = 65`?** A hobby servo turns between 0° and 180°, and many tutorials assume that "straight ahead" is exactly 90°. But the arm snaps onto the shaft in steps of about 17° (the SG90 shaft has 21 teeth), and the bracket is rarely perfectly square to the car. So instead of fighting the arm, we **measured** the real straight-ahead angle with `Test_Servo`. On our car it turned out to be **65°**.

**Why `sweep = 60`?** The sensor looks **left = centre + sweep = 125°** and **right = centre − sweep = 5°**.

- 60° is wide enough to see both sides before choosing a turn.
- It is narrow enough that the sensor doesn't stare at the car's own wheels and body.
- We tried it on the car and it worked best. (It is also the value from the tutorial this project grew out of: 90° ± 60°.)

**Heads up:** with centre 65, the right side is only 5° away from the servo's 0° end stop. If your servo **buzzes** when looking right, lower `sweep` to about 50 (right = 15°, left = 115°).

### How to change them

1. **Find your centre.** Upload `Test_Servo`, type angles until the sensor looks straight ahead, and note the number.
2. **Put it in `centre`** in `Obstacle_Avoiding_Car.ino`.
3. **Pick a `sweep`** that keeps both sides inside 0–180°. The rule is `sweep` ≤ `centre` and `sweep` ≤ 180 − `centre`. A margin of about 10° from the ends is kind to the servo.
4. **Check it.** Put the same two numbers at the top of `Test_Servo` and type `l`, `c` and `r`. The sensor must look left, straight, then right.

| centre | sweep | Looks left | Looks right |
|--------|-------|-----------|-------------|
| 90 | 60 | 150° | 30° |
| 65 (ours) | 60 | 125° | 5° |
| 65 | 50 | 115° | 15° |

**Left and right swapped?** The servo on our car turns left as the angle goes **up**. If yours turns the other way, swap the `+` and `-` in these two lines of the main program:

```cpp
int left  = look(centre + sweep);   // change to centre - sweep
int right = look(centre - sweep);   // change to centre + sweep
```

---

## 7. Tuning the behaviour

All settings are at the top of the main program, under `TUNE THESE`:

| Setting | Default | What it does | Try |
|---------|---------|--------------|-----|
| `stepTime` | 50 | Milliseconds driven per forward step. Lower means a slower car on average | 30 slower, 80 faster |
| `limit` | 30 | Distance in cm that counts as an obstacle | Raise it if the car bumps into things |
| `reverseTime` | 300 | Milliseconds spent backing up | Raise it if it needs more room to turn |
| `turnTime` | 250 | Milliseconds of turning, about 90° on our floor | Raise if turns are too small, lower if too big |
| `centre` | 65 | Servo angle for straight ahead | See [Section 6](#6-why-the-servo-uses-65-and-60-and-how-to-change-it) |
| `sweep` | 60 | How far the sensor looks left and right | See [Section 6](#6-why-the-servo-uses-65-and-60-and-how-to-change-it) |
| `testMotors` | `false` | `true` runs only a forward, back, right, left motor test | Handy if you change the wiring |

---

## 8. Troubleshooting

| Symptom | Likely cause | What to do |
|---------|--------------|------------|
| Upload fails or no port appears | Charge-only USB cable, wrong board or port, missing CH340 driver | Try another data cable, choose **Arduino Uno** and the right port, install the CH340 driver |
| Upload fails with the battery connected | Two 5V sources fighting | Switch the battery OFF and unplug the driver 5V → Arduino 5V wire while uploading |
| Nothing happens on battery power | Switch off, batteries flat or reversed, loose 5V / GND wire, 5V jumper removed | Check the Arduino's power light and every power wire |
| Sensor says "no echo", or always 400 | Trig and Echo swapped, loose wire, no power | Run `Test_Sensor` |
| The sensor works but the car ignores obstacles | Obstacle is soft, thin or at an angle | Test with a flat box. Ultrasound misses fabric, thin poles and sloped surfaces |
| The sensor looks the wrong way at start | Wrong `centre` or arm fitted off | Run `Test_Servo`, refit the arm, set `centre` |
| The servo buzzes at one end | `sweep` too large for your `centre` | Lower `sweep` (see Section 6) |
| It turns toward the obstacle instead of away | Servo left / right swapped, or the motors are swapped | Swap `+` / `-` in the two `look()` lines, or swap the left and right motor wires |
| The car spins in circles instead of going straight | One motor is wired backwards | Run `Test_Motors` and swap the wires of the wheel that turns the wrong way |
| A wheel never moves | Loose motor wire or terminal screw | Re-tighten, check the wire at the motor tab |
| The car is very slow, or the motors hum | Low batteries or loose wires | Recharge the cells and re-tighten the screw terminals |
| The Arduino restarts when the motors start | Batteries low, or a loose 5V / GND wire | Recharge, and check the driver → Arduino 5V and GND wires |
| Turns are too small or too big | `turnTime` doesn't suit your floor | Adjust `turnTime` |
| It hesitates a long way from obstacles | `limit` too high | Lower `limit` |

**Good to know:** the HC-SR04 sees a narrow cone (about 15°) from about 2 cm to 4 m. It cannot see drops such as stairs and it can miss objects lower than the sensor.

---

## 9. Ideas to extend the project

These are not in the code yet, but the car has room for them. Free pins: 2, 12, 13 and A0–A5 (keep pins 0 and 1 free for USB).

- **Bluetooth control** with an HC-05 / HC-06 module (the module's RX pin needs a voltage divider).
- **Light following** with two LDR light sensors on A0 and A1.
- **A mode button** that switches between avoiding, light following and Bluetooth.
- **Line following** or **table-edge detection** with two IR sensors facing down.
- A **buzzer** (active type) for beeps, **LEDs** as headlights, or a small **OLED screen** that shows the distance.

---

## Credits

- The idea and the original wiring come from a YouTube obstacle avoiding robot tutorial by **Lee Curiosity**. This version has been rewritten with stop-and-go driving, median filtering, braking, a configurable servo centre and test sketches for every part.
- Diagrams in `docs/images` were drawn for this project. Photos show our own build.

If this project helped you, give it a star on GitHub and share your own build!
