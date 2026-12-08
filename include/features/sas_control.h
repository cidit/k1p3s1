#pragma once

#include <Arduino.h>
#include <LibRobus.h>
#include <features/robot_state.h>
#include "Adafruit_TCS34725.h"

Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);

namespace sas_control
{

    uint16_t _threshold = 500; // Seuil max de valeur C pour déterminer si une balle est détectée

    MegaServo upper_SAS;
    MegaServo lower_SAS;

    uint8_t _angle_upper_open = 160;
    uint8_t _angle_lower_open = 80;
    uint8_t _angle_upper_close = 100;
    uint8_t _angle_lower_close = 30;

    uint32_t _MAX_FIRE_RATE = 1000;

    uint32_t _TIME_FOR_SAS_CHANGE = 400;

    uint32_t _time_at_upper_entry_change;
    uint32_t _time_at_lower_entry_change;

    uint32_t _time_at_sas_change = 0;

    void _open_upper_sas()
    {
        lower_SAS.write(_angle_upper_open);
        _time_at_upper_entry_change = millis();
    }
    void _open_lower_sas()
    {
        upper_SAS.write(_angle_lower_open);
        _time_at_lower_entry_change = millis();
    }
    void _close_upper_sas()
    {
        lower_SAS.write(_angle_upper_close);
        _time_at_upper_entry_change = millis();
    }
    void _close_lower_sas()
    {
        upper_SAS.write(_angle_lower_close);
        _time_at_lower_entry_change = millis();
    }

    void empty_sas()
    {
        if (robot_state::sas_current_state == robot_state::BUSY)
        {
            return;
        }
        robot_state::_change_sas_state(robot_state::BUSY);
        _close_upper_sas();
        _open_lower_sas();
        _time_at_sas_change = millis();
    }

    void fill_sas()
    {
        if (robot_state::sas_current_state == robot_state::BUSY)
        {
            return;
        }
        robot_state::_change_sas_state(robot_state::BUSY);
        _close_lower_sas();
        _open_upper_sas();
        _time_at_sas_change = millis();
    }

    void begin(uint8_t _upper_SAS_pin, uint8_t _lower_SAS_pin)
    {
        bool _is_connected = false;
        upper_SAS.attach(_upper_SAS_pin);
        lower_SAS.attach(_lower_SAS_pin);
        // empty_sas();
        // delay(700);
        fill_sas();

        // Serial.println("Color View Test!");
        if (tcs.begin())
        {
            // Serial.println("Found sensor");
            _is_connected = true;
        }
        else
        {
            // Serial.println("No TCS34725 found ... check your connections");
        }
        if (_is_connected)
        {
            Serial.println("FEATURE READY : SAS_CONTROL");
        }
        else
        {
            Serial.println("FEATURE ERROR : SAS_CONTROL ---> CHECK CONNECTIONS");
        }
    }

    void update()
    {
        if (millis() > _time_at_sas_change + _TIME_FOR_SAS_CHANGE)
        {
            robot_state::_change_sas_state(robot_state::READY);
        }
        if (robot_state::robot_current_state == robot_state::EN_JEU)
        {
            uint16_t _clear, _red, _green, _blue;
            tcs.setInterrupt(false); // turn on LED

            tcs.getRawData(&_red, &_green, &_blue, &_clear);

            tcs.setInterrupt(true); // turn off LED

            // Affichage des valeurs RGBC

/*             Serial.print("R:\t");
            Serial.print(_red);
            Serial.print("\tG:\t");
            Serial.print(_green);
            Serial.print("\tB:\t");
            Serial.println(_blue);
            Serial.print("\tC:\t");
            Serial.println(_clear); */

            // Si une balle est détectée, le chrono redémarre
            if (_clear > _threshold)
            {
                Serial.println("Ball detected");
                robot_state::_time_since_full = millis();

                empty_sas();

                return;
            }

            fill_sas();
        }
    }
}
