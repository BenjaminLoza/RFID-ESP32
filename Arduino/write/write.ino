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

byte blockAddress = 2;
byte newBlockData[16];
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
  int lectura = 0;
  int salto = 0;
  String inputString = "-327+18-75+2#4+4#1+15-68+1#11+1#1+18-62+2#13+20#1+1-59+1#16+8-6+2-2+6-54+1#12+4#1+8-16+2-52+1#11+7#2+6-18+1-50+1#9+7-1+5-73+1#8+5-82+1#8+3-85+1#5+5-85+1#4+6-86+1#3+7-86+1#4+7-85+1#5+5-86+1#5+6-85+2#5+5-86#8+3-86+1#7+3-86+1#7+2-15+8-6+4#1+4-50#6+2-9+6#9+1-4+1#6+4-49+1#6-8+4#3+11-5+5#3+1-52+1#10+1#1+3#6+2#1+7-4+4#4-9+2-36+1#2+4-1+1#2+1-4+5#2+2#2+1-3+2-1+3-4+1#1-55+8#2+1-6+1-4+2-10+2-4+1-57+5#2+1#1+1-7+1-14+2-64+5-2+2-21+1-67+3-98+1-94+1-4+1-20+1-75+1-19+1-76+2-16+1-3+1#3+3-66+4-22+2#4+1-67+2-23+5-66+4-10+1-83+4-9+1-1+17-3+2-60+5-9+9-75+5-20+3-70+5-17+6-71+8-91+8-78+1-12+9-74+1-15+9-72+1-16+20-79+14-45+9-35+7-43+9-88+8-48+1-40+5-50+1#1-40+2-52+1-42";

  while (blockAddress < 63) {
    // Authenticate the specified block using KEY_A = 0x60
    if (mfrc522.PCD_Authenticate(0x60, blockAddress, &key, &(mfrc522.uid)) != 0) {
      Serial.println("ERROR1");
      return;
    }
    // Limpiar bloque
    memset(newBlockData, 0, 16);

    // Copiar 16 bytes seguros
    for (int i = 0; i < 16; i++) {
      if (lectura < inputString.length())
        newBlockData[i] = inputString[lectura++];
      else
        newBlockData[i] = 0;  // relleno correcto
    }
    if (mfrc522.MIFARE_Write(blockAddress, newBlockData, 16) != 0) {
      Serial.println("Write failed.");
      return;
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
  Serial.println("WRITE OK. DOING DUMP...\n");

  // Hacer un dump completo (nuevo ciclo limpio)
  MFRC522Debug::PICC_DumpToSerial(mfrc522, Serial, &(mfrc522.uid));

  Serial.println("LLEGUE.");
  delay(2000);  // Delay for readability
}