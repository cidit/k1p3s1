#include <Arduino.h>
#include <Decodeur.h>

// struct MotorPins {
//     uint8_t speed_pin, direction_pin;
// };


Decodeur commander(&Serial);
uint8_t speed_pin = 2, direction_pin = 47;

void setup() {
    Serial.begin(115200);
    pinMode(speed_pin, OUTPUT);
    pinMode(direction_pin, OUTPUT);
}

void loop() {
    commander.refresh();
    if (commander.isAvailable()) {
        Serial.println("Received: " + String(commander.getMessage()));
        auto cmd = commander.getCommandString();
        if (cmd == "power%") {
            auto speed = commander.getArg(0);
            Serial.print("Setting power to: " + String(speed));
            auto pwm = abs(speed * 255);
            Serial.print("Setting pwm to: " + String(pwm));
            if (speed < 0) {
                digitalWrite(direction_pin, LOW);
                analogWrite(speed_pin, pwm);
            } else {
                digitalWrite(direction_pin, HIGH);
                analogWrite(speed_pin, pwm);
            }
        }
    }
}