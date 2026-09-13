#include "Arduino.h"
#include "SoftwareSerial.h"

// put function declarations here:
int myFunction(int, int);
SoftwareSerial espSerial(7, 8); // RX, TX
bool led_state = LOW; // The current state of the LED
unsigned long previousMillis = 0; // will store last time LED was updated
const long LED_ON_TIME = 50; // LED on time in milliseconds
const long LED_OFF_TIME = 2000; // LED off time in milliseconds

void setup() {
  // put your setup code here, to run once:

  // Serial to PC
  Serial.begin(9600);
  Serial.setTimeout(10);
  Serial.print("Hello World!\n"); 

  // Serial to ESP8266 ESP01
  espSerial.begin(9600);
  espSerial.setTimeout(10);

  // espSerial.print("AT\r\n");

  // Initialize the digital pin as an output.
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:

  if (espSerial.available()) {
    Serial.write(espSerial.read());
  } 

  // Read data from Serial Monitor and send to ESP module
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    espSerial.write(input.c_str());
    espSerial.write('\r\n'); // 

    Serial.print("Data sent to ESP: \n'\r");
    Serial.println(input);
  }

  unsigned long currentMillis = millis();
  if (led_state == LOW && currentMillis - previousMillis >= LED_OFF_TIME) {
    led_state = HIGH; // Turn the LED on
    previousMillis = currentMillis; // Remember the time
  } else if (led_state == HIGH && currentMillis - previousMillis >= LED_ON_TIME) {
    led_state = LOW; // Turn the LED off
    previousMillis = currentMillis; // Remember the time
  }
  
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}
