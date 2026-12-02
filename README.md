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

* ESP32 DevKit V1 (ESP32 WROOM 32): 1 x $4.63 = $4.63
* DS3231 RTC module: 1 x $3.00 = $3.00
* CR2032 or LIR2032 coin cell: 1 x $0.50 = $0.50
* 28BYJ48 5V stepper motor with ULN2003 driver board: 3 x $3.00 = $9.00
* A3144 hall effect sensor: 3 x $0.50 = $1.50
* Neodymium magnet 3 x 2 mm: 3 x $0.30 = $0.90
* 10k ohm resistor: 3 x $0.05 = $0.15
* 5V 2A DC power supply: 1 x $6.00 = $6.00
* DC barrel jack socket: 1 x $1.00 = $1.00
* 100 uF electrolytic capacitor: 1 x $0.20 = $0.20
* Perfboard 5 x 7 cm: 1 x $1.00 = $1.00
* Dupont jumper wires (1 set): 1 x $2.00 = $2.00
* PLA filament (per kg): 0.25 x $20.00 = $5.00
* Printed disc labels (adhesive paper): 1 x $1.00 = $1.00
* M3 x 60 mm screws: 4 x $0.15 = $0.60
* M3 nuts: 10 x $0.03 = $0.30
* M3 x 8 mm screws: 8 x $0.05 = $0.40
* Double sided foam tape: 1 x $1.00 = $1.00

Total cost: $38.18 USD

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
