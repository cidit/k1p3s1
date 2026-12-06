#pragma once
#include <Arduino.h>
#include <LibRobus.h>
#include <Arduino.h>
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

    int angle_open_haut = 160;
    int angle_open_bas = 80;
    int angle_ferme_haut = 100;
    int angle_ferme_bas = 30;

    enum ShooterState {
        IDLE,
        PREPARING,
        ACCELERATING,
        READY_TO_SHOOT, // we have the right speed to shoot
        SHOOTING
    };
    
    ShooterState _state = IDLE;

    void lancer(){
        servoHaut.write(angle_ferme_haut);
        delay(1000);
        servoBas.write(angle_open_bas);
        delay(1000);
        servoBas.write(angle_ferme_bas);
        delay(1000);
        servoHaut.write(angle_open_haut);
        delay(1000);
    }

    void speed_up(int vitesse = 35){
        for (int i = 0; i <= vitesse; i += 10)
        {

        }
    }

    void begin(){
        servoBas.attach(servo_b);
        servoHaut.attach(servo_h);
        ESC_G.attach(esc_g);
        ESC_D.attach(esc_d);

        Serial.println("FEATURE READY : TURRET_SHOOTING");
    }


    int temp_speed_up = 2000;
    unsigned long start_time = millis();
    int speed_actuel;
    int target_speed = 45;
    
    void update()
    {
        if (_state == PREPARING){
            speed_actuel = 25;
            ShooterState _state = PREPARING;
            ESC_G.write(0);
            ESC_D.write(0);
            delay(00);
        }
        pre_shoot();
        if (start_time + temp_speed_up > millis() ){
            speed_actuel += 10;
            Serial.print("Vitesse : ");
            Serial.println(speed_actuel);
            ESC_D.write(speed_actuel);
            ESC_G.write(speed_actuel);
            start_time = millis();
        }
        if (speed_actuel == target_speed)





        delay(5000);
        lancer();
    }
}