#include <Arduino.h>
#include <LibRobus.h>

// #include <features/EXEMPLE_SPEED_FEATURE.h>
#include <features/robot_state.h>
// #include <features/button_code.h>
// #include <features/random_turret_aiming.h>
// #include <features/detect_ball.h>
#include <features/turret_shooting.h>
// #include <features/lcd_screen.h>

uint32_t _time_max = 5000; // Temps max entre les balles pour mettre fin au jeu

void setup()
{
  BoardInit();
  // my_example_speed_feature::begin();
  robot_state::begin();
  // random_turret_aiming::begin();
  // button_code::begin(13);
  // lcd_screen::begin();
  turret_shooting::begin();
  robot_state::skip_to_game();
  // detect_ball::begin();
}

auto angle_sum = 0;

void loop()
{
  //Serial.println("Loop running");
  robot_state::update();
  turret_shooting::update();
  // lcd_screen::update(robot_state::score);

  // robot_state::update();
  // turret_shooting::update();
/*   robot_state::update();
  button_code::update();

  if (button_code::_state == button_code::DONE and button_code::code != 0)
  {
    switch (button_code::code)
    {
    case 1:
      if (robot_state::robot_previous_state != robot_state::EN_JEU)
      {
        robot_state::game_start();
        lcd_screen::wake_screen();
      }
      else
      {
        robot_state::game_stop();
        lcd_screen::_state = lcd_screen::FINISHED;
      }
      break;
    case 2:
      robot_state::game_stop();
      lcd_screen::_state = lcd_screen::FINISHED;
      break;
    }
    button_code::code = 0;
  }
  // lcd_screen::update();

  random_turret_aiming::update(120.0);
 */
}