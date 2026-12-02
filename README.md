# Kinetic Desk Clock

A mechanical desk clock that uses moving mechanical components to display time in an unconventional, visually engaging way. Instead of relying entirely on a conventional digital display, the clock uses physical motion to represent time.

An ESP32 reads a DS3231 real time clock and turns three discs, one each for hours, minutes and seconds, using 28BYJ48 stepper motors. Each disc turns behind a small window in the front panel, and the correct mark stops under the window. A magnet and a hall sensor on every disc let the clock find its zero position.

The CAD, code and documentation were drafted with help from an AI assistant (Claude).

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

## BOM and total cost

Name,Quantity,Price/unit (USD),Purpose,Links
ESP32 DevKit V1 (ESP32 WROOM 32),1,6.13,Main controller for timekeeping motors and sensors,https://amzn.in/d/01c62SWs 
DS3231 RTC module,1,4.35,Keeps accurate time,https://amzn.in/d/0dVqp4fN
CR2032 or LIR2032 coin cell,1,1.60,Backup power for the RTC,https://amzn.in/d/0hbzW94P
28BYJ48 5V stepper motor with ULN2003 driver board,3,4.72 x 2,Drives the hours minutes and seconds discs,https://amzn.in/d/001T5MWX
A3144 hall effect sensor,3,2.24,Finds the zero position of each disc,https://amzn.in/d/07OxIsMM
Neodymium magnet 3 x 2 mm,1,3.22,Reference point for each hall sensor,https://amzn.in/d/0bcOgazS
10k ohm resistor,3,4.07,Pull up for each hall sensor output,https://amzn.in/d/0irTyKQK
5V 2A DC power supply,1,3,Powers the clock and motors,https://amzn.in/d/05yfK3A3
DC barrel jack socket,1,4.84,Power input,https://amzn.in/d/0hYBKEEC
100 uF electrolytic capacitor,1,2.14,Steadies the 5V supply,https://amzn.in/d/0hIROhwr
Perfboard 5 x 7 cm,1,3.22,Mounts and connects the electronics,https://amzn.in/d/08spccpW
Dupont jumper wires (1 set),1 set,3.28,Connections between parts,https://amzn.in/d/0hsIxL7V
Printed disc labels (adhesive paper),1,3.43,Tick marks and numbers on each disc,https://amzn.in/d/01DHZ9KO
M3 x 60 mm screws,4,6.56,Clamp the housing stack together,https://amzn.in/d/0d1cUwqj
M3 nuts,10,3.39,Four for the long screws and six for the motor screws,https://amzn.in/d/00BQo9Gl
M3 x 8 mm screws,8,1.86,Mount the motors with two spare,https://amzn.in/d/01tJ2IOu
Double sided foam tape,1,2.14,Holds the boards inside the housing,https://amzn.in/d/03eNLVWO

Total cost: $64.91 USD

Prices are per unit. Some Amazon listings are multi packs, so the amount paid at checkout can be higher than the total above. The Amazon link for each part is in BOM.csv.

## CAD

Disc

![Disc](disc.png)

Test coupon

![Test coupon](test.png)

Motor plate

![Motor plate](motor.png)

Front panel

![Front panel](front.png)

Housing

![Housing](housing.png)

Space frame

![Space frame](space_frame.png)

## Circuit and wiring

Wiring

![Wiring](wiring.png)

Circuit

![Circuit](circuit.png)
