# RFID Lock Box

We built this RFID lock box for our ECE 100 final project. Instead of turning a key, the user holds a card up to the reader. An Arduino Uno checks the card’s ID, controls a servo that moves the lock, and shows the result on an LCD.

**Project status:** Complete.

**Project team:** [@a1nstrade](https://github.com/a1nstrade) and [@AlexVilla1224](https://github.com/AlexVilla1224)

## Demo

https://github.com/user-attachments/assets/b06a94b6-99bb-45ab-83b5-f3f904812f27


## How it works

1. At startup, the Arduino moves the servo to the locked position (0°). The LCD prompts the user with `Scan Your Card`.
2. When the MFRC522 reader detects a card or tag, the Arduino compares its unique identifier (UID) with the one authorized UID stored in the sketch. The length and every byte must match.
3. For a match, the LCD shows `ACCESS GRANTED` and the servo turns to 90°. After five seconds, the servo returns to 0° and the LCD shows `BOX LOCKED`. The Arduino ignores additional scans during those five seconds.
4. For an unknown card or tag, the servo stays locked. The LCD shows `ACCESS DENIED` and `Invalid Card` for two seconds, then prompts the user to scan again.

## Hardware

Arduino Uno, MFRC522 RFID reader, RFID card and tag, servo motor, 16 × 2 LCD, breadboard, jumper wires, power supply, and lock box enclosure, and LCD contrast potentiometer.

## Wiring

### MFRC522 RFID reader

| Reader pin | Connection |
| --- | --- |
| SDA / SS | Uno D10 |
| SCK | Uno D13 |
| MOSI | Uno D11 |
| MISO | Uno D12 |
| IRQ | Unused |
| GND | Uno GND |
| RST | Uno D9 |
| 3.3V | Uno 3.3V |

Use 3.3 V level shifting on the signals from the Uno to the reader (SDA / SS, SCK, MOSI, and RST).

### 16 × 2 LCD

| LCD pin | Connection |
| --- | --- |
| VSS | Uno GND |
| VDD | Uno 5V |
| VO | Center pin of the contrast potentiometer |
| RS | Uno D8 |
| RW | Uno GND |
| E | Uno A0 |
| D0 to D3 | Unused |
| D4 | Uno D4 |
| D5 | Uno D5 |
| D6 | Uno D6 |
| D7 | Uno D7 |
| A / LED+ | Backlight supply through a resistor if required by the display |
| K / LED− | Uno GND |

The LCD uses A0 for its enable signal because the RFID reader uses D11 for MOSI.

### Servo motor

| Servo lead | Connection |
| --- | --- |
| Signal | Uno A1 |
| Power | External regulated supply rated for the servo |
| Ground | External supply ground and Uno GND |

## Arduino sketch

Open [RFID_Final.ino](RFID_Final/RFID_Final/RFID_Final.ino) in the Arduino IDE. All three files belong to the same sketch and open as tabs.

* [RFID_Final.ino](RFID_Final/RFID_Final/RFID_Final.ino) controls the servo, tracks the five second unlock interval, and selects the message for each scan.
* [RFID_Functions.ino](RFID_Final/RFID_Final/RFID_Functions.ino) reads the card and compares its UID with the stored ID.
* [LCD_Display.ino](RFID_Final/RFID_Final/LCD_Display.ino) initializes the display and writes its two lines of text.

The sketch uses the `SPI`, `MFRC522`, `Servo`, and `LiquidCrystal` libraries. To run it, select **Arduino Uno** and the port connected to the board, then upload the sketch.
To register a different card, open the Serial Monitor at 9600 baud and scan the card. Copy the printed UID bytes into `authorizedUID` in `RFID_Functions.ino`, then upload the sketch again.
