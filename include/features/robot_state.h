#pragma once

#include <Arduino.h>

namespace robot_state
{
    uint32_t _allowed_empty_time = 15000; // Temps max entre les balles pour mettre fin au jeu

    enum RobotState
    {
        VEILLE,
        EN_JEU,
        FIN_JEU,
    };

    enum GameState
    {
        SHOOTING,
        TURNING,
    };

    enum SASState
    {
        READY,
        BUSY,
    };

    RobotState robot_current_state = VEILLE;
    RobotState robot_previous_state = VEILLE;

    GameState game_current_state = SHOOTING;
    GameState game_previous_state = SHOOTING;

    SASState sas_current_state = READY;
    SASState sas_previous_state = READY;

    uint32_t game_start_time = 0;
    uint32_t score = 0;

    uint32_t _time_since_full = 0;

    void _change_robot_state(RobotState next_state)
    {
        robot_previous_state = robot_current_state;
        robot_current_state = next_state;
    }

    void _change_game_state(GameState next_state)
    {
        game_previous_state = game_current_state;
        game_current_state = next_state;
    }

    void _change_sas_state(SASState next_state)
    {
        sas_previous_state = sas_current_state;
        sas_current_state = next_state;
    }

    void game_start()
    {
        Serial.println("Que la partie commence!");
        _change_robot_state(EN_JEU);
        game_start_time = millis();
        _time_since_full = millis();
        score = 0;
    }

    void skip_to_game()
    {
        game_start();
    }

    uint32_t time_elapsed()
    {
        if (robot_current_state == EN_JEU)
        {
            return millis() - game_start_time;
        }
        else
        {
            return 0;
        }
    }

    void game_stop()
    {

        Serial.println("Partie terminée");
        Serial.print("Pointage:\t");
        Serial.println(score);

        _change_robot_state(FIN_JEU);
    }

    void game_sleep()
    {
        Serial.println("Stop! Le robot entre en veille");
        _change_robot_state(VEILLE);
    }

    void begin()
    {
        Serial.println("FEATURE READY : ROBOT STATE");
    }

    void update()
    {

        if (robot_current_state == EN_JEU)
        {
            if (robot_previous_state != EN_JEU)
            {
                robot_previous_state = robot_current_state;
            }
            if (millis() - _time_since_full > _allowed_empty_time)
            {
                game_stop();
            }
            score++;
        }
    }

}