#include <SPI.h>
#include <MFRC522.h>
 
#define SS_PIN 10
#define RST_PIN 9
#define LED_G 5 //define green LED pin
#define LED_R 4 //define red LED
#define RELAY 3 //relay pin
#define BUZZER 2 //buzzer pin
#define ACCESS_DELAY 2000  //time in milliseconds to keep the door open
#define DENIED_DELAY 1000  //time in milliseconds to keep the red LED on and buzzer sounding
MFRC522 mfrc522(SS_PIN, RST_PIN);   // Create MFRC522 instance.
 
void setup() 
{
  Serial.begin(9600);   // Initiate a serial communication
  SPI.begin();          // Initiate  SPI bus
  mfrc522.PCD_Init();   // Initiate MFRC522
  pinMode(LED_G, OUTPUT); // define green LED pin as output
  pinMode(LED_R, OUTPUT); // define red LED pin as output
  pinMode(RELAY, OUTPUT); // define relay pin as output
  pinMode(BUZZER, OUTPUT); // define buzzer pin as output
  noTone(BUZZER);  // turn off buzzer
  digitalWrite(RELAY, HIGH);  // turn off relay
  Serial.println("Put your card to the reader...");  // Show message on serial monitor
  Serial.println();  

}
void loop() 
{
  // Look for new cards
  if ( ! mfrc522.PICC_IsNewCardPresent()) // If a new card is present
  {
    return;
  }
  // Select one of the cards
  if ( ! mfrc522.PICC_ReadCardSerial()) // If we can read the card
  {
    return;  // If we can read the card, continue
  }
  //Show UID on serial monitor
  Serial.print("UID tag :"); // Show UID on serial monitor
  String content= ""; // Create a string to hold the UID
  byte letter; // Create a byte to hold the letter
  for (byte i = 0; i < mfrc522.uid.size; i++) // Loop through the UID bytes
  {
     Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");  // If the byte is less than 0x10, print a leading zero
     Serial.print(mfrc522.uid.uidByte[i], HEX); // Print the byte in HEX
     content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));  // If the byte is less than 0x10, add a leading zero to the string
     content.concat(String(mfrc522.uid.uidByte[i], HEX));// Add the byte in HEX to the string
  }
  Serial.println(); // Print a new line
  Serial.print("Message : "); //  Print "Message : " on the serial monitor
  content.toUpperCase(); // Convert the string to uppercase
  if (content.substring(1) == "XX XX XX XX") //change here the UID of the card/cards that you want to give access
  {
    Serial.println("Authorized access"); // Print "Authorized access" on the serial monitor
    Serial.println();  // Print a new line
    delay(500); // Delay for 500 milliseconds
    digitalWrite(RELAY, HIGH); // turn on relay
    digitalWrite(LED_G, HIGH);  // turn on green LED
    delay(ACCESS_DELAY);   // keep the door open for ACCESS_DELAY milliseconds
    digitalWrite(RELAY, LOW);// turn off relay
    digitalWrite(LED_G, LOW);  // turn off green LED
  }
 
 else   {  // If the UID does not match
    Serial.println(" Access denied");  // Print "Access denied" on the serial monitor
    digitalWrite(LED_R, HIGH);  // turn on red LED
    tone(BUZZER, 300);  // turn on buzzer at 300 Hz
    delay(DENIED_DELAY);  //  keep the red LED on and buzzer sounding for DENIED_DELAY milliseconds
    digitalWrite(LED_R, LOW);   //  turn off red LED
    noTone(BUZZER); // turn off buzzer
  }
}
