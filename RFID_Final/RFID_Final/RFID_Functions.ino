/*
  MFRC522 RFID reader to Arduino Uno R3
  SDA / SS  → D10
  SCK       → D13
  MOSI      → D11
  MISO      → D12
  IRQ       → Unused
  GND       → GND
  RST       → D9
  3.3V      → 3.3V

  Use 3.3V level shifting on signals from the Uno to the reader:
  SDA / SS, SCK, MOSI, and RST.
*/
#include <SPI.h>
#include <MFRC522.h>

//MFRC522 wiring
#define SS_PIN 10
#define RST_PIN 9

//Create the RFID reader object
MFRC522 rfid(SS_PIN, RST_PIN);

// the AUTHORIZED Card ID
const byte authorizedUID[] = {
  0x5A, 0x74, 0x17, 0xA5
};

// initialize the RFID reader
void setupRFID() {
  SPI.begin();
  rfid.PCD_Init();
  delay(4);
  Serial.println("RFID Reader Ready.");
}

// detect and read a card/tag
bool readCard() {
  // is any RFID card nearby?
  if (!rfid.PICC_IsNewCardPresent()) {
    return false;
  }
  // read card's UID
  if (!rfid.PICC_ReadCardSerial()) {
    return false;
  }
  Serial.print("Scanned UID: ");
  // print each UID byte
  for (byte i = 0; i < rfid.uid.size; i++) {

    if (rfid.uid.uidByte[i] < 0x10) {
      Serial.print("0");
    }
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();
  return true;
}

// check if card is authorized
bool isAuthorized() {
  //UID must have the same length
  if (rfid.uid.size != sizeof(authorizedUID)) {
    return false;
  }
  // compare every UID byte
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] != authorizedUID[i]) {
      return false;
    }
  }
  // all bytes matched
  return true;
}
// End communication with card
void finishCard() {
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
