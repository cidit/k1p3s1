#pragma once
#include <Arduino.h>
#include <LibRobus.h>
#include <LiquidCrystal.h>
#include <features/robot_state.h>
#include <features/pi_comm.h>
#include <features/buzzer.h>

LiquidCrystal lcd(22, 23, 24, 25, 26, 27);
#pragma region PO_DATA
byte po_0x0a[8] = {
    0b00110,
    0b00110,
    0b00011,
    0b00100,
    0b01001,
    0b01010,
    0b10010,
    0b10001};
byte po_0x1a[8] = {
    0b00100,
    0b11111,
    0b00000,
    0b00000,
    0b10001,
    0b11011,
    0b01010,
    0b10001};
byte po_0x2a[8] = {
    0b01100,
    0b01100,
    0b11000,
    0b00100,
    0b10010,
    0b01010,
    0b01001,
    0b10001};
byte po_1x0a[8] = {
    0b10000,
    0b01010,
    0b01001,
    0b00100,
    0b00011,
    0b00000,
    0b00000,
    0b00000};
byte po_1x1a[8] = {
    0b11111,
    0b01110,
    0b00100,
    0b11111,
    0b00000,
    0b11111,
    0b00000,
    0b00000};
byte po_1x2a[8] = {
    0b00001,
    0b01010,
    0b10010,
    0b00100,
    0b11000,
    0b00000,
    0b00000,
    0b00000};
byte po_0x0b[8] = {
    0b00110,
    0b00110,
    0b00011,
    0b00100,
    0b01001,
    0b01010,
    0b10010,
    0b10001};
byte po_0x1b[8] = {
    0b00100,
    0b11111,
    0b00000,
    0b00000,
    0b10001,
    0b01010,
    0b01010,
    0b10001};
byte po_0x2b[8] = {
    0b01100,
    0b01100,
    0b11000,
    0b00100,
    0b10010,
    0b01010,
    0b01001,
    0b10001};
byte po_1x0b[8] = {
    0b10000,
    0b10000,
    0b01000,
    0b01000,
    0b00100,
    0b00011,
    0b00000,
    0b00000};
byte po_1x1b[8] = {
    0b11111,
    0b01110,
    0b10001,
    0b10001,
    0b01110,
    0b00000,
    0b11111,
    0b00000};
byte po_1x2b[8] = {
    0b00001,
    0b00001,
    0b00010,
    0b00010,
    0b00100,
    0b11000,
    0b00000,
    0b00000};
byte po_0x0c[8] = {
    0b00110,
    0b00110,
    0b00011,
    0b00100,
    0b01001,
    0b01011,
    0b10010,
    0b10001};
byte po_0x1c[8] = {
    0b00100,
    0b11111,
    0b00000,
    0b00000,
    0b10001,
    0b01010,
    0b01010,
    0b10001};
byte po_0x2c[8] = {
    0b01100,
    0b01100,
    0b11000,
    0b00100,
    0b10010,
    0b11010,
    0b01001,
    0b10001};
byte po_1x0c[8] = {
    0b10000,
    0b01000,
    0b01000,
    0b00100,
    0b00011,
    0b00000,
    0b00000,
    0b00000};
byte po_1x1c[8] = {
    0b11111,
    0b01110,
    0b00100,
    0b01110,
    0b10001,
    0b11111,
    0b00000,
    0b00000};
byte po_1x2c[8] = {
    0b00001,
    0b00010,
    0b00010,
    0b00100,
    0b11000,
    0b00000,
    0b00000,
    0b00000};

byte *frame_a[] = {
    po_0x0a, po_0x1a, po_0x2a,
    po_1x0a, po_1x1a, po_1x2a};
byte *frame_b[] = {
    po_0x0b, po_0x1b, po_0x2b,
    po_1x0b, po_1x1b, po_1x2b};
byte *frame_c[] = {
    po_0x0c, po_0x1c, po_0x2c,
    po_1x0c, po_1x1c, po_1x2c};
#pragma endregion PO_DATA
#pragma region LOADING_DATA
byte loading_0x0[8] = {
    0b00000,
    0b00000,
    0b00011,
    0b00111,
    0b01111,
    0b11110,
    0b11100,
    0b11000};
byte loading_1x0[8] = {
    0b00000,
    0b00000,
    0b11000,
    0b11100,
    0b11110,
    0b01111,
    0b00111,
    0b00011};
byte loading_0x1[8] = {
    0b11000,
    0b11100,
    0b11110,
    0b01111,
    0b00111,
    0b00011,
    0b00000,
    0b00000};
byte loading_1x1[8] = {
    0b00011,
    0b00111,
    0b01111,
    0b11110,
    0b11100,
    0b11000,
    0b00000,
    0b00000};
byte empty[8] = {
    0b00000,
    0b00000,
    0b00000,
    0b00000,
    0b00000,
    0b00000,
    0b00000,
    0b00000};
byte *loading_frame_a[] = {
    empty, loading_1x0, loading_0x1, loading_1x1};
byte *loading_frame_b[] = {
    loading_0x0, empty, loading_0x1, loading_1x1};
byte *loading_frame_c[] = {
    loading_0x0, loading_1x0, loading_0x1, empty};
byte *loading_frame_d[] = {
    loading_0x0, loading_1x0, empty, loading_1x1};
#pragma endregion LOADING_DATA
namespace lcd_screen
{
    enum State
    {
        OFF,
        IDLE,
        DETECT,
        GAME,
        FINISHED
    };

    State _state = IDLE;
    State _previousstate = OFF;

    uint32_t _time_between_faces = 1000;
    uint32_t _time_at_face_change;
    uint32_t _time_between_updates = 500;
    uint32_t _time_at_update;
    uint8_t _frame = 0;
    uint32_t _quicksilver = 0;
    uint32_t _time_to_display_score = 0;
    uint32_t _time_to_display_milestone = 0;
    uint32_t _time_to_display_highscore = 0;

    void sleep_screen()
    {
        _state = IDLE;
    }

    void wake_screen()
    {
        _state = IDLE;
    }
    void search_player(){
        _state = DETECT;
    }
    void playing(){
        _state = GAME;
    }
    void ending_screen()
    {
        _state = FINISHED;
    }

    void draw_image(
        int width,
        int height,
        byte *data[],
        int position_y,
        int position_x)
    {
        int total = width * height;

        for (int i = 0; i < total; i++)
        {
            int slot = i; // One CGRAM slot per glyph

            lcd.createChar(slot, data[i]);

            int x = position_x + (i % width);
            int y = position_y + (i / width);

            lcd.setCursor(x, y);
            lcd.write(byte(slot));
        }
    }

    void begin()
    {   
        Serial.begin(115200);
        // Wait for LCD power and controller to stabilize
        delay(50);
        // Initialize LCD
        lcd.begin(16, 4);

        // Clear previous contents

        // Test that communication works
        lcd.setCursor(0, 0);
        lcd.print("LCD INITIALIZED");

        delay(50);

        _state = DETECT;
        lcd.clear();

        Serial.println("FEATURE READY : LCD_SCREEN");
    }
    void display_titlescreen()
    {   
        lcd.setCursor(1, 0);
        lcd.print("PONG FU PANDA");
        lcd.setCursor(2, 2);
        lcd.print("APPUYEZ SUR");
        lcd.setCursor(3, 3);
        lcd.print("LE BOUTON!");
    }
    void display_detect()
    {
        lcd.setCursor(2, 0);
        lcd.print("RECHERCHE DU");
        lcd.setCursor(5, 1);
        lcd.print("JOUEUR");
        switch (_frame)
        {
        case 0:
            draw_image(2, 2, loading_frame_a, 2, 7);
            break;
        case 1:
            draw_image(2, 2, loading_frame_b, 2, 7);
            break;
        case 2:
            draw_image(2, 2, loading_frame_c, 2, 7);
            break;
        case 3:
            draw_image(2, 2, loading_frame_d, 2, 7);
            break;
        }
    }
    void display_game(uint32_t score)
    {
        lcd.setCursor(5, 2);
        lcd.print("SCORE:");
        if (score - _time_to_display_score > 100)
        {
            lcd.setCursor(0, 3);

            // Clear the row
            lcd.print("                ");

            // Calculate number of digits
            int digits = String(score).length();

            // Center horizontally
            int position = (16 - digits) / 2;

            lcd.setCursor(position, 3);
            lcd.print(score);
            _time_to_display_score = score;
        }
        if (score - _time_to_display_milestone > 10000)
        {
            draw_image(3, 2, frame_b, 0, 6);
            buzzer::checkpoint_sfx();

        }
        if (score - _time_to_display_milestone > 12000)
        {
            draw_image(3, 2, frame_a, 0, 6);
            _time_to_display_milestone = millis();
        }

    } 
    void display_gameover(uint32_t score){
        if (millis() - _time_to_display_highscore > 5000){
            lcd.setCursor(2,2);
            lcd.print("SCORE FINAL:");

            lcd.setCursor(0, 3);

            // Clear the row
            lcd.print("                ");

            // Calculate number of digits
            int digits = String(score).length();

            // Center horizontally
            int position = (16 - digits) / 2;

            lcd.setCursor(position, 3);
            lcd.print(score);
        }
        else
        {
            lcd.setCursor(0, 0);
            lcd.print("FIN DE LA PARTIE");
            draw_image(3, 2, frame_c, 2, 6);
        }
    }
    void update(uint32_t score)
    {   
        switch (robot_state::robot_current_state)
        {
            case robot_state::VEILLE:
                wake_screen();
                break;

            case robot_state::EN_JEU:
                playing();
                break;

            case robot_state::FIN_JEU:
                ending_screen();
                break;
        }
        if (pi_comm::tracking_state == pi_comm::LOST and _state == GAME){
                search_player();
        }
        if (_previousstate != _state)
        {
            lcd.clear();
            if (_state == GAME)
            {
                draw_image(3, 2, frame_a, 0, 6);
            }
            if (_state == FINISHED)
            {
                _time_to_display_highscore = millis();
            }
            _previousstate = _state;
        }

        switch (_state)
        {
        case OFF:
            break;

        case DETECT:
            if (millis() - _quicksilver > 500)
            {
                display_detect();
                _frame++;
                _quicksilver = millis();
                if (_frame == 4)
                {
                    _frame = 0;
                }
            };
            break;

        case IDLE:
            display_titlescreen();
            break;

        case GAME:
            display_game(score);
            break;

        case FINISHED:
            display_gameover(score);
            break;
        }
    }
}
