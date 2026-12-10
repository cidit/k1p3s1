#include <Arduino.h>
#include <Decodeur.h>

Decodeur pi_comm(&Serial3);

void setup()
{
    Serial.begin(115200);

    Serial3.begin(115200);
}

void loop()
{
    auto now = millis();
    pi_comm.refresh();

    if (now % 5000 == 0)
    {
        Serial3.println("heartbeat " + String(millis()));
        Serial.println(String(millis()) + "> heartbeat sent");
    }

    if (pi_comm.isAvailable())
    {
        Serial.println("got message: " + pi_comm.getMessage());

        // auto cmd = pi_comm.getCommandString();
        // if (cmd == "right_high") {
            
        // }
    }
}

// Arduino Mega: Reads newline-terminated messages from Serial1 (Pin 19 RX1 / Pin 18 TX1)
// and prints them to the Serial Monitor (USB Serial at 115200 baud).

/*const unsigned long PC_BAUD = 115200;
const unsigned long ESP32_BAUD = 115200;

String incomingLine = "";
unsigned long packetCount = 0;

void setup() {
  Serial.begin(PC_BAUD);
  Serial1.begin(ESP32_BAUD);

  while (!Serial) {
    ; // Wait for USB serial on boards that require it
  }

  Serial.println("=== Arduino Mega Serial1 Test Ready ===");
  Serial.println("Listening on Serial1 (RX1 = Pin 19, TX1 = Pin 18)...");
}

void loop() {
  while (Serial1.available() > 0) {
    char c = static_cast<char>(Serial1.read());

    if (c == '\r') {
      continue; // Ignore carriage return
    }

    if (c == '\n') {
      packetCount++;
      Serial.print("[#");
      Serial.print(packetCount);
      Serial.print("] Received: ");
      Serial.println(incomingLine);
      incomingLine = "";
    } else {
      incomingLine += c;
      // Guard against runaway buffer if no '\n' arrives
      if (incomingLine.length() > 256) {
        Serial.println("[WARN] Line exceeded 256 chars without newline; clearing buffer.");
        incomingLine = "";
      }
    }
  }
}*/
/*#include <Arduino.h>
 
#define UART1_BAUD 115200
 
void setup() {
  Serial.begin(115200);
  Serial1.begin(UART1_BAUD); // RX1 = pin 19, TX1 = pin 18
}
 
void loop() {
  if (Serial1.available()) {
    auto val = Serial1.readString();
    Serial.println(val);
  }
}
 */