#pragma once

#include <Arduino.h>
#include <Decodeur.h>

namespace pi_comm
{    
    constexpr uint32_t CONNECTION_TIMEOUT_DETECT = 5000; // ms

    enum TrackingState {
        LOST,
        FOUND,
        DISCONNECTED
    };
    
    Decodeur _comm(&Serial3);
    
    TrackingState tracking_state = LOST;
    uint32_t last_command_time = 0;
    float offset = 0;

    bool is_communication_broken() {
        return last_command_time + CONNECTION_TIMEOUT_DETECT < millis();
    }

    void begin()
    {
        Serial3.begin(115200);
    }

    void update()
    {
        _comm.refresh();

        if (_comm.isAvailable())
        {
            auto command = _comm.getCommandString();
            Serial.println(_comm.getMessage());
            if (command == "OFFSET") {
                offset = _comm.getArg(0);
                tracking_state = FOUND;
                last_command_time = millis();
            } else if (command == "LOST") {
                tracking_state = LOST;
                last_command_time = millis();
            }
        }
    }
}