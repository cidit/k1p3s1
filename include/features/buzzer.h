
#pragma once
#include <Arduino.h>
#include <LibRobus.h>
#include <features/robot_state.h>
#include <features/pi_comm.h>

static const int game_start_notes[][3] = {
    {3951, 100, false},
    {0,16, false},
    {3951, 100, false},
    {0,16, false},
    {3951, 100, false},
    {0,16, false},
    {3951, 100, false},
    {0,16, false},
    {3520, 100, false},
    {0,132, false},
    {3520, 100, false},
    {0,16, false},
    {3520, 100, false},
    {0,16, false},
    {2960, 100, false},
    {0,132, false},
    {2960, 100, false},
    {0,180, false},
    {3520, 300, true},
    {0,16, false}
};

static const int game_over_notes[][3] = {
    {3136, 150, false},
    {0,16, false},
    {2960, 150, false},
    {0,16, false},
    {3136, 150, false},
    {0,180, false},
    {2960, 150, false},
    {0,16, false},
    {2637, 150, false},
    {0,16, false},
    {2960, 150, false},
    {0,180, false},
    {2637, 150, false},
    {0,16, false},
    {2349, 150, false},
    {0,16, false},
    {2637, 150, false},
    {0,180, false},
    {1975, 150, false},
    {0,180, false},
    {1975, 650, true},
    {0,180, false}
};

static const int title_song_notes[][3] = {
    {1760, 333, false},
    {1975, 167, false},
    {2349, 500, false},
    {2960, 2667, false},

    {3951, 150, false},
    {0,16, false},
    {3951, 150, false},
    {0,16, false},
    {3951, 150, false},
    {0,16, false},
    {3951, 150, false},
    {0,16, false},
    {3520, 150, false},
    {0,180, false},
    {3520, 150, false},
    {0,16, false},
    {3520, 150, false},
    {0,16, false},
    {2960, 150, false},
    {0,180, false},
    {2960, 150, false},
    {0,180, false},
    {3520, 667, false},

    {2637, 2333, false},

    {3136, 150, false},
    {0,16, false},
    {2960, 150, false},
    {0,16, false},
    {3136, 150, false},
    {0,180, false},
    {2960, 150, false},
    {0,16, false},
    {2637, 150, false},
    {0,16, false},
    {2960, 150, false},
    {0,180, false},
    {2637, 150, false},
    {0,16, false},
    {2349, 150, false},
    {0,16, false},
    {2637, 150, false},
    {0,180, false},
    {1975, 150, false},
    {0,180, false},
    {1975, 667, false},
    {0,4333, false},

    {1760, 140, false},
    {0,10,false},
    {1760, 140, false},
    {0,10,false},
    {1975, 140, false},
    {0,10,false},
    {1975, 140, false},
    {0,10,false},
    {2349, 140, false},
    {0,160,false},

    {2960,450,false},
    {2637,450,false},
    {2349,450,false},
    {2637,150,false},
    {2960,300,false},
    {2637,150,false},
    {2960,150,false},

    {3951, 140, false},
    {0,10, false},
    {3951, 140, false},
    {0,10, false},
    {3951, 140, false},
    {0,10, false},
    {3951, 140, false},
    {0,10, false},
    {3520, 140, false},
    {0,160, false},
    {3520, 140, false},
    {0,10, false},
    {3520, 140, false},
    {0,10, false},
    {2960, 140, false},
    {0,10, false},
    {3951,150,false},
    {2960, 140, false},
    {0,160, false},
    {3520, 300, false},

    {3951,300,false},
    {2960,450,false},
    {2637,450,false},
    {2349,450,false},
    {2349,450, false},
    {1760, 140, false},
    {0,10,false},
    {1975, 150, false},

    {3136, 140, false},
    {0,10, false},
    {2960, 140, false},
    {0,10, false},
    {3136, 140, false},
    {0,160, false},
    {2960, 140, false},
    {0,10, false},
    {2637, 140, false},
    {0,10, false},
    {2960, 140, false},
    {0,160, false},
    {2637, 140, false},
    {0,10, false},
    {2349, 140, false},
    {0,10, false},
    {2637, 140, false},
    {0,160, false},
    {1975, 140, false},
    {0,160, false},
    {1975, 667, false},
    {0,4333, false}
};

static const int points_notes[][3] = {
    {1760,75,false},
    {1975,75,false},
    {2349,75,false},
    {1864,75,false},
    {2093,75,false},
    {2489,75,false},
    {1975,75,false},
    {2217,75,false},
    {2637,75,false}
};

static const int detected_notes[][3] = {
    {1975,75,false},
    {2673,250,true}
};

namespace buzzer
{
    enum State
    {
        OFF,
        IDLE,
        TITLE,
        DETECTED,
        READY,
        POINTS,
        FINISHED
    };

    State _state = OFF;
    State _previousstate = OFF;

    static int current_note = 0;
    static unsigned long note_start = 0;
    static bool playing_note = false;
    static bool found_player = false;
    static bool gamestarted = false;

    static const int (*current_song)[3] = nullptr;
    static int current_song_size = 0;

    void play_song(const int song[][3], int song_size, bool loop)
    {
        if (current_song != song)
        {
            AX_BuzzerOFF();

            current_song = song;
            current_song_size = song_size;

            current_note = 0;
            playing_note = false;
        }

        unsigned long now = millis();

        // Song finished
        if (current_note >= current_song_size)
        {
            if (loop)
            {
                current_note = 0;
                playing_note = false;
            }
            else
            {
                AX_BuzzerOFF();

                current_song = nullptr;
                current_song_size = 0;
                current_note = 0;
                playing_note = false;

                _state = IDLE;
                return;
            }
        }

        // Start note
        if (!playing_note)
        {
            note_start = now;
            playing_note = true;

            if (current_song[current_note][0] == 0)
            {
                AX_BuzzerOFF();
                return;
            }

            AX_BuzzerON(
                current_song[current_note][0],
                current_song[current_note][1]
            );

            return;
        }

        // Check duration
        if (now - note_start >= current_song[current_note][1])
        {
            AX_BuzzerOFF();
            current_note++;
            playing_note = false;
            return;
        }
    }

    void begin()
    {
        Serial.println("FEATURE READY : AX_BUZZER");
    }

    void checkpoint_sfx()
    {
        _state = POINTS;
    }
    void stop()
    {
        AX_BuzzerOFF();

        current_song = nullptr;
        current_song_size = 0;
        current_note = 0;
        playing_note = false;

        _state = OFF;
    }
    void update()
    {   
        Serial.println(_state);
        if (robot_state::robot_current_state == robot_state::VEILLE)
        {
            _state = TITLE;
        }

        if (robot_state::robot_current_state == robot_state::FIN_JEU)
        {
            _state = FINISHED;
        }

        if (robot_state::robot_current_state == robot_state::EN_JEU)
        {
            if (found_player and _state != DETECTED)
            {
                if (not gamestarted and _state != READY)
                {
                    _state = READY;
                }
            }
            else
            {
                if (pi_comm::tracking_state == pi_comm::FOUND)
                {
                    _state = DETECTED;
                }
                else
                {   
                    stop();
                    _state = IDLE;
                }
            }
        }

        switch (_state)
        {
            case OFF:
                break;

            case IDLE:
                AX_BuzzerOFF();
                break;

            case TITLE:
                play_song(title_song_notes, 120, true);
                break;

            case DETECTED:
                found_player = true;
                play_song(detected_notes, 2, false);
                break;

            case READY:
                play_song(game_start_notes, 19, false);
                break;

            case POINTS:
                play_song(points_notes, 9, false);
                break;

            case FINISHED:
                play_song(game_over_notes, 21, false);
                break;
        }
    }
}
