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
    pi_comm.refresh();
    if (millis() % 5000 == 0)
    {
        Serial1.println("heartbeat " + String(millis()));
        Serial.println(String(millis()) + "> heartbeat sent");
    }

    if (pi_comm.isAvailable())
    {
        auto msg = pi_comm.getMessage();
        Serial.println(String(millis()) + "> Got message: " + String(msg));
    }
}