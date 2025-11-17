#include <MFRC522v2.h>
#include <MFRC522DriverSPI.h>
//#include <MFRC522DriverI2C.h>
#include <MFRC522DriverPinSimple.h>
#include <MFRC522Debug.h>

// Learn more about using SPI/I2C or check the pin assigment for your board: https://github.com/OSSLibraries/Arduino_MFRC522v2#pin-layout
MFRC522DriverPinSimple ss_pin(5);

MFRC522DriverSPI driver{ ss_pin };  // Create SPI driver
//MFRC522DriverI2C driver{};     // Create I2C driver
MFRC522 mfrc522{ driver };  // Create MFRC522 instance

MFRC522::MIFARE_Key key;

byte blockAddress = 4;
//byte newBlockData[16] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};   // CLEAR DATA
byte bufferblocksize = 18;
byte blockDataRead[18];

void setup() {
  Serial.begin(115200);  // Initialize serial communication
  while (!Serial)
    ;  // Do nothing if no serial port is opened (added for Arduinos based on ATMEGA32U4).



  mfrc522.PCD_Init();  // Init MFRC522 board.

  // Prepare key - all keys are set to FFFFFFFFFFFF at chip delivery from the factory.
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }
}

void loop() {
  String outputString = "";
  // Check if a new card is present
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    delay(500);
    return;
  }

  // Display card UID
  Serial.print("----------------\nCard UID: ");
  MFRC522Debug::PrintUID(Serial, (mfrc522.uid));
  Serial.println();



  int blockAddress = 4;
  int salto = 0;
  while (blockAddress < 63) {
    // Authenticate the specified block using KEY_A = 0x60
    if (mfrc522.PCD_Authenticate(0x60, blockAddress, &key, &(mfrc522.uid)) != 0) {
      Serial.println("ERROR1");
      return;
    }
    // Read the block
    byte size = 18;
    if (mfrc522.MIFARE_Read(blockAddress, blockDataRead, &size) != 0) {
      Serial.println("ERROR2");
      return;
    }
    if (memcmp(blockDataRead, "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0", 16) == 0) {
      Serial.println(outputString);
      Serial.println("Fin");
      return;
    }
    for (int i = 0; i < 16; i++) {
      outputString += (char)blockDataRead[i];
    }
    blockAddress++;
    salto++;
    if (salto == 3) {
      blockAddress++;
      salto = 0;
    }
  }

  // Halt communication with the card
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

  Serial.println(outputString);

  delay(2000);  // Delay for readability
}