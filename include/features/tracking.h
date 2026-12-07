#pragma once
#include <Arduino.h>
#include <LibRobus.h>
#include <features/robot_state.h>
#include <features/pi_comm.h>
#include <utils/pid.h>
#include <utils/timer.h>
#include <utils/misc.h>

namespace trackingcontroller
{
    PidK  pidk {.p=0.0005,.i=0,.d=0.01};
    PidContext pid = make_pid(pidk,0);
    TimerContext timer = make_timer(us_from_s(0.2),0);
    float output = 0;

    void begin()
    {
        Serial.println("print 1");
        pid.enabled = true;
    }
    void update()
    {
        auto now = micros();
        if (timer_ready(timer,now)){
            Serial.println("print 3");
            if(pi_comm::is_communication_broken()){
                Serial.println("C cooked");
            }
            auto delta = timer_delta(timer,now);    
            timer_update_fixed(timer,now);
            if (pi_comm::tracking_state == pi_comm::FOUND)
            {
                Serial.println("print 4");
                Serial.println(pi_comm::offset);
                output = pid_compute_next(pid,pi_comm::offset,delta);
                Serial.println(output,8);
                output = constrain(output,-0.3,0.3);
                MOTOR_SetSpeed(0, output);
                MOTOR_SetSpeed(1, -output);
            }
        }
        
    }
}