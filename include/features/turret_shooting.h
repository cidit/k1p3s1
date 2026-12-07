#pragma once
#include <Arduino.h>
#include <LibRobus.h>
#include <features/robot_state.h>

namespace turret_shooting
{

    const int esc_g = 11;
    const int esc_d = 10;
    const int servo_b = 9;
    const int servo_h = 6;

    MegaServo servoBas;
    MegaServo servoHaut;
    MegaServo ESC_G;
    MegaServo ESC_D;

    void pente_acceleration(uint8_t v_depart, uint8_t v_fin, int rythme)
    {
        // envoiUdp("pente d'accélération");

        for (uint8_t i = v_depart; i <= v_fin; i += 10)
        {
            ESC_D.write(i);
            delay(rythme);
            Serial.print("vitesse : ");
            Serial.println(i);
            // envoiUdp("Vitesse: " + String(i));
        }
    }
    int angle_open_haut = 160;
    int angle_open_bas = 80;
    int angle_ferme_haut = 100;
    int angle_ferme_bas = 30;

    enum ShooterState
    {
        IDLE,
        PREPARING,
        ACCELERATING,
        READY, // we have the right speed to shoot
        SHOOTING
    };

    ShooterState _state = IDLE;

    uint32_t _TIME_FOR_PREPARING = 5000;
    uint32_t _TIME_BETWEEN_INCREASES = 5000;
    uint32_t _TIME_FOR_READYING = 3000;
    uint32_t _TIME_BETWEEN_ENTRY_CHANGES = 1000;

    int speed_actuel = 0;
    int target_speed = 15;

    uint32_t _time_at_preparing;
    uint32_t _time_at_accelerating;
    uint32_t _time_at_ready;

    uint32_t _time_at_upper_entry_change;
    uint32_t _time_at_lower_entry_change;

    bool _is_ready = false;
    bool _has_shot = false;

    void _set_speed(int speed)
    {
        ESC_D.write(speed);
        ESC_G.write(speed);
        Serial.println("Speed set to " + String(speed));
    }

    void _open_upper_entry()
    {
        servoHaut.write(angle_open_haut);
        _time_at_upper_entry_change = millis();
    }
    void _open_lower_entry()
    {
        servoBas.write(angle_open_bas);
        _time_at_lower_entry_change = millis();
    }
    void _close_upper_entry()
    {
        servoHaut.write(angle_ferme_haut);
        _time_at_upper_entry_change = millis();
    }
    void _close_lower_entry()
    {
        servoBas.write(angle_ferme_bas);
        _time_at_lower_entry_change = millis();
    }

    void prepare_to_shoot()
    {
        _state = PREPARING;
        speed_actuel = 15;
        _time_at_preparing = millis();
        _open_upper_entry();
        _close_lower_entry();
        _set_speed(0);
    }

    void ready_to_shoot()
    {
        _has_shot = false;
        _open_upper_entry();
        _close_lower_entry();
        Serial.println("Robot has closed lower and opened upper");
    }

    void _shoot_once()
    {
        _state = SHOOTING;
        Serial.println("Shoot once");
        _close_upper_entry();
    }

    void begin()
    {
        servoBas.attach(servo_b);
        servoHaut.attach(servo_h);
        ESC_G.attach(esc_g, 1000, 2000);
        ESC_D.attach(esc_d, 1000, 2000);
        _open_upper_entry();
        _close_lower_entry();

        /*         ESC_D.write(0);
                delay(5000);
                pente_acceleration(25, 35, 5000); */

        Serial.println("FEATURE READY : TURRET_SHOOTING");
    }

    void update()
    {
        if (robot_state::robot_current_state != robot_state::EN_JEU)
        {
            _state = IDLE;
            _set_speed(0);
        }

        if (_state == IDLE)
        {
            if (robot_state::robot_current_state == robot_state::EN_JEU)
            {
                Serial.println("Turret is preparing");
                prepare_to_shoot();
            }
            return;
        }

        if (_state == PREPARING)
        {
            if (millis() - _time_at_preparing > _TIME_FOR_PREPARING)
            {
                Serial.println("Turret is accelerating");

                _set_speed(speed_actuel);
                _time_at_accelerating = millis();
                _state = ACCELERATING;
            }
            return;
        }

        if (_state == ACCELERATING)
        {

            if (speed_actuel == target_speed)
            {
                _is_ready = true;
                _time_at_ready = millis();
                Serial.println("set to millis");
                speed_actuel = 0; // to block the condition above
            }
            else if (millis() - _time_at_accelerating > _TIME_BETWEEN_INCREASES)
            {
                Serial.println("Turret has accelerated");

                speed_actuel += 10;
                _set_speed(speed_actuel);
                _time_at_accelerating = millis();
            }

            if (_is_ready and millis() - _time_at_ready > _TIME_FOR_READYING)
            {
                _set_speed(target_speed);
                Serial.println("Turret is ready to shoot");
                _state = READY;
                // ready_to_shoot();
            }

            return;
        }

        if (_state == READY)
        {
            if (robot_state::game_current_state == robot_state::SHOOTING)
            {
                _shoot_once();
            }

            return;
        }

        if (_state == SHOOTING)
        {
            if (!_has_shot)
            {
                if (millis() - _time_at_upper_entry_change > _TIME_BETWEEN_ENTRY_CHANGES) // Checks if enough time has passed since upper entry was closing
                {
                    _close_upper_entry();
                    _open_lower_entry(); // leaves the path open for the ball to slide down and get shot
                    _has_shot = true;
                }
            }
            else if (millis() - _time_at_lower_entry_change > _TIME_BETWEEN_ENTRY_CHANGES) // checks if enough time has passed since a ball has been shot
            {
                ready_to_shoot();
                // robot_state::game_current_state = robot_state::TURNING;
            }

            return;
        }
    }
}