#include <Arduino.h>
#include <LibRobus.h>

#include <features/robot_state.h>
#include <features/button_code.h>
// #include <features/random_turret_aiming.h>
// #include <features/detect_ball.h>
#include <features/turret_shooting.h>
#include <features/sas_control.h>
#include <features/lcd_screen.h>
//#include <features/buzzer.h>
#include <features/tracking.h>



void setup()
{
  BoardInit();
  lcd_screen::begin();
  robot_state::begin();
  button_code::begin(13);
  turret_shooting::begin(11, 10);
  sas_control::begin(40, 41);
  pi_comm::setup();
  trackingcontroller::begin();
  //buzzer::begin();
  // random_turret_aiming::begin();
  //robot_state::skip_to_game();
}

auto angle_sum = 0;

void loop()
{

  //Serial.println("Loop running");
  button_code::update();
  robot_state::update();
  sas_control::update();
  turret_shooting::update();
  lcd_screen::update(robot_state::score);
  pi_comm::loop();
  trackingcontroller::update();
  //buzzer::update();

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