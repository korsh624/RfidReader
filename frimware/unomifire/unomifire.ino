#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10   // SDA
#define RST_PIN 9   // RST

MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(115200);
  SPI.begin();
  mfrc522.PCD_Init();
//  Serial.println("Поднесите карту...");
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  // Показать raw UID
//  Serial.print("RAW UID: ");
//  for (byte i = 0; i < mfrc522.uid.size; i++) {
//    if (mfrc522.uid.uidByte[i] < 0x10) Serial.print("0");
//    Serial.print(mfrc522.uid.uidByte[i], HEX);
//    Serial.print(" ");
//  }
//  Serial.println();

  // Вычисляем ID как (b2 << 16) | (b1 << 8) | b0
  // (т.е. берем байты в порядке 2,1,0)
  uint32_t id = 0;
  // Защита на случай коротких UID (обычно size==4)
  byte b0 = (mfrc522.uid.size > 0) ? mfrc522.uid.uidByte[0] : 0;
  byte b1 = (mfrc522.uid.size > 1) ? mfrc522.uid.uidByte[1] : 0;
  byte b2 = (mfrc522.uid.size > 2) ? mfrc522.uid.uidByte[2] : 0;

  id = ((uint32_t)b2 << 16) | ((uint32_t)b1 << 8) | (uint32_t)b0;

//  Serial.print("Mapped decimal ID: ");
  Serial.println(id);

  // Еще вывод в hex того, что мы собрали
//  Serial.print("Used hex bytes (b2 b1 b0): ");
//  if (b2 < 0x10) Serial.print("0");
//  Serial.print(b2, HEX); Serial.print(" ");
//  if (b1 < 0x10) Serial.print("0");
//  Serial.print(b1, HEX); Serial.print(" ");
//  if (b0 < 0x10) Serial.print("0");
//  Serial.print(b0, HEX); Serial.println();

  // завершаем работу с картой
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

  delay(500); // небольшая пауза
}
