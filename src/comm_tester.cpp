#include <Arduino.h>
#include <Decodeur.h>

Decodeur pi_comm(&Serial1);

void setup()
{
    Serial.begin(115200);
    Serial1.begin(115200);
}

void loop()
{
    auto now = millis();
    pi_comm.refresh();

    if (now % 5000 == 0)
    {
        Serial1.println("heartbeat " + String(millis()));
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