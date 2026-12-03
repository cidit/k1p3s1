#pragma once
#include <Arduino.h>
#include <LibRobus.h>

#include <features/robot_state.h>

namespace turret_shooting
{
    void begin()
    {
        // Write initialize code here
        
        Serial.println("FEATURE READY : TURRET_SHOOTING");
    }

    void update()
    {
        // Write async action (once per loop) here
    }
}