# Kinetic Desk Clock

![Complete clock](view-comp.png)

A mechanical desk clock that uses moving mechanical components to display time in an unconventional, visually engaging way. Instead of relying entirely on a conventional digital display, the clock uses physical motion to represent time.

Three rotating discs show hours, minutes and seconds. Each disc turns behind a small window in the front panel, and the correct mark stops under the window.

## How it works

1. An ESP32 reads the time from a DS3231 real time clock.
2. Every second, minute and hour it turns the matching disc forward by one mark using a 28BYJ48 stepper motor and a ULN2003 driver board.
3. A magnet on each disc and an A3144 hall sensor let the clock find the zero position at start up and again every night at 03:00.
4. The discs only turn forward, so gear backlash never changes the displayed time.

## Components

* ESP32 DevKit V1 (ESP32 WROOM 32), 1: Main controller for timekeeping motors and sensors
* DS3231 RTC module, 1: Keeps accurate time
* CR2032 or LIR2032 coin cell, 1: Backup power for the RTC
* 28BYJ48 5V stepper motor with ULN2003 driver board, 3: Drives the hours minutes and seconds discs
* A3144 hall effect sensor, 3: Finds the zero position of each disc
* Neodymium magnet 3 x 2 mm, 3: Reference point for each hall sensor
* 10k ohm resistor, 3: Pull up for each hall sensor output
* 5V 2A DC power supply, 1: Powers the clock and motors
* DC barrel jack socket, 1: Power input
* 100 uF electrolytic capacitor, 1: Steadies the 5V supply
* Perfboard 5 x 7 cm, 1: Mounts and connects the electronics
* Dupont jumper wires (1 set), 1: Connections between parts
* PLA filament (per kg), 0.25: Printed housing discs and plates
* Printed disc labels (adhesive paper), 1: Tick marks and numbers on each disc
* M3 x 60 mm screws, 4: Clamp the housing stack together
* M3 nuts, 10: Four for the long screws and six for the motor screws
* M3 x 8 mm screws, 8: Mount the motors with two spare
* Double sided foam tape, 1: Holds the boards inside the housing

The full list with prices is in BOM.csv.

## Pin mapping

ESP32 power
* VIN: 5V rail
* GND: common ground
* 3V3: powers the RTC and the hall sensor pull up resistors

ULN2003 motor drivers (ESP32 pin to driver input)
* Hours: GPIO13 to IN1, GPIO14 to IN2, GPIO27 to IN3, GPIO26 to IN4
* Minutes: GPIO25 to IN1, GPIO33 to IN2, GPIO32 to IN3, GPIO23 to IN4
* Seconds: GPIO16 to IN1, GPIO17 to IN2, GPIO18 to IN3, GPIO19 to IN4
* Each driver board: 5V and GND from the power rails, and the 28BYJ48 plugs into its motor socket

DS3231 RTC
* VCC: 3V3
* GND: ground
* SDA: GPIO21
* SCL: GPIO22

A3144 hall sensors
* Hours OUT: GPIO34
* Minutes OUT: GPIO35
* Seconds OUT: GPIO36
* VCC to 5V and GND to ground on every sensor
* Each OUT also goes through a 10k resistor to 3V3

Power
* Barrel jack centre pin: 5V rail, sleeve: ground
* 100 uF capacitor across the 5V rail and ground, longer leg to 5V
* Typical load is about 1 A, so a 5V 2A supply leaves a good margin

## Files

CAD
* Each part is a print ready STL file: BackCover, HousingTube, MotorPlate, SpacerFrame, FrontPanel and Disc (print 3)
* TestCoupon.stl is a small test print for the shaft hole and magnet pocket sizes, print it first
* Complete.stl is the whole clock assembled, for reference only

view-comp.png is a screenshot of the complete assembly, shown at the top of this page.

CODE
* bringup_test.ino tests the hardware one piece at a time, run it first
* kinetic_clock.ino is the clock program

BOM.csv lists every part with quantity, price per unit in USD and purpose. The estimated total is about $39.55 USD.

## Build and run

1. Print the test coupon, then the parts, in PLA with 0.2 mm layers and about 20 percent infill.
2. Press a magnet into each disc and glue an A3144 into each pocket on the motor plate.
3. Screw the motors to the back of the motor plate and push a disc onto each shaft.
4. Stack the back cover, tube, motor plate, spacer and front panel, and clamp them with four M3 x 60 bolts.
5. Wire the electronics using the pin mapping above.
6. Install the Arduino IDE, the ESP32 board package and the RTClib library by Adafruit.
7. Upload bringup_test.ino and open the Serial Monitor at 115200 baud. Send i to check the clock chip, h to check the hall sensors, 1, 2 or 3 to turn a motor, and p1, p2 or p3 to measure the hall trigger point.
8. Upload kinetic_clock.ino. Send T HH MM SS to set the time and H to home the discs.


## Credits

* RTClib by Adafruit
* Arduino core for the ESP32 by Espressif
* An AI assistant (Claude) helped draft the documentation
