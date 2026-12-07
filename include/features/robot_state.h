#pragma once

#include <Arduino.h>
#include <features/detect_ball.h>

namespace robot_state
{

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

    RobotState robot_current_state = VEILLE;
    RobotState robot_previous_state = VEILLE;
    GameState game_current_state = SHOOTING;
    GameState game_previous_state = SHOOTING;
    uint32_t game_start_time = 0;
    uint32_t score = 0;

    void _change_state(RobotState next_state)
    {
        robot_previous_state = robot_current_state;
        robot_current_state = next_state;
    }


    void game_start()
    {
        Serial.println("Que la partie commence!");
        _change_state(EN_JEU);
        game_start_time = millis();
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

        _change_state(FIN_JEU);
    }

    void game_sleep()
    {
        Serial.println("Stop! Le robot entre en veille");
        _change_state(VEILLE);
    }

    void begin()
    {
        Serial.println("FEATURE READY : ROBOT STATE");
    }

    void update()
    {
        if (robot_current_state == EN_JEU)
        {
            score++;
        }
    }

}