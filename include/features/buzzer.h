#pragma once
#include <Arduino.h>
#include <LibRobus.h>
#include <features/robot_state.h>

static const int game_start_notes[][3] = {
    {3951, 100, false}, // B
    {0,16, false},
    {3951, 100, false},  // B
    {0,16, false},
    {3951, 100, false}, // B
    {0,16, false},
    {3951, 100, false},  // B
    {0,16, false},
    {3520, 100, false},  // A
    {0,132, false},
    {3520, 100, false}, // A
    {0,16, false},
    {3520, 100, false},  // A
    {0,16, false},
    {2960, 100, false}, // F#
    {0,132, false},
    {2960, 100, false},  // F#
    {0,180, false},
    {3520, 300, true},  // A
    {0,16, false}
    };

static const int game_over_notes[][3]={
    {3136, 150, false}, // G
    {0,16, false},
    {2960, 150, false}, // F#
    {0,16, false},
    {3136, 150, false}, // G
    {0,180, false},
    {2960, 150, false}, // F#
    {0,16, false},
    {2637, 150, false}, // E
    {0,16, false},
    {2960, 150, false}, // F#
    {0,180, false},
    {2637, 150, false}, // E
    {0,16, false},
    {2349, 150, false}, // D
    {0,16, false},
    {2637, 150, false}, // E
    {0,180, false},
    {1975, 150, false}, // B
    {0,180, false},
    {1975, 650, true}, // B
    {0,180, false}
};

static const int title_song_notes[][3]={
    {1760, 333, false}, // A
    {1975, 167, false}, // B
    {2349, 500, false}, // D
    {2960, 2667, false}, // F#
    
    {3951, 150, false}, // B
    {0,16, false},
    {3951, 150, false},  // B
    {0,16, false},
    {3951, 150, false}, // B
    {0,16, false},
    {3951, 150, false},  // B
    {0,16, false},
    {3520, 150, false},  // A
    {0,180, false},
    {3520, 150, false}, // A
    {0,16, false},
    {3520, 150, false},  // A
    {0,16, false},
    {2960, 150, false}, // F#
    {0,180, false},
    {2960, 150, false},  // F#
    {0,180, false},
    {3520, 667, false},  // A

    {2637, 2333, false}, // E

    {3136, 150, false}, // G
    {0,16, false},
    {2960, 150, false}, // F#
    {0,16, false},
    {3136, 150, false}, // G
    {0,180, false},
    {2960, 150, false}, // F#
    {0,16, false},
    {2637, 150, false}, // E
    {0,16, false},
    {2960, 150, false}, // F#
    {0,180, false},
    {2637, 150, false}, // E
    {0,16, false},
    {2349, 150, false}, // D
    {0,16, false},
    {2637, 150, false}, // E
    {0,180, false},
    {1975, 150, false}, // B
    {0,180, false},
    {1975, 667, false}, // B
    {0,4333, false},

    {1760, 140, false}, // A
    {0,10,false},
    {1760, 140, false}, // A
    {0,10,false},
    {1975, 140, false}, // B
    {0,10,false},
    {1975, 140, false}, // B
    {0,10,false},
    {2349, 140, false}, // B
    {0,160,false},

    {2960,450,false}, // F#
    {2637,450,false}, // E
    {2349,450,false}, // D
    {2637,150,false}, // E
    {2960,300,false}, // F#
    {2637,150,false}, // E
    {2960,150,false}, // F#

    {3951, 140, false}, // B
    {0,10, false},
    {3951, 140, false},  // B
    {0,10, false},
    {3951, 140, false}, // B
    {0,10, false},
    {3951, 140, false},  // B
    {0,10, false},
    {3520, 140, false},  // A
    {0,160, false},
    {3520, 140, false}, // A
    {0,10, false},
    {3520, 140, false},  // A
    {0,10, false},
    {2960, 140, false}, // F#
    {0,10, false},
    {3951,150,false}, // B 
    {2960, 140, false},  // F#
    {0,160, false},
    {3520, 300, false},  // A

    {3951,300,false}, // B
    {2960,450,false}, // F#
    {2637,450,false}, // E
    {2349,450,false}, // D
    {2349,450, false}, // B
    {1760, 140, false}, // A
    {0,10,false},
    {1975, 150, false}, // B

    {3136, 140, false}, // G
    {0,10, false},
    {2960, 140, false}, // F#
    {0,10, false},
    {3136, 140, false}, // G
    {0,160, false},
    {2960, 140, false}, // F#
    {0,10, false},
    {2637, 140, false}, // E
    {0,10, false},
    {2960, 140, false}, // F#
    {0,160, false},
    {2637, 140, false}, // E
    {0,10, false},
    {2349, 140, false}, // D
    {0,10, false},
    {2637, 140, false}, // E
    {0,160, false},
    {1975, 140, false}, // B
    {0,160, false},
    {1975, 667, false}, // B
    {0,4333, false},
    };

static const int points_notes[][3]={
    {1760,75,false},
    {1975,75,false},
    {2349,75,false},
    {1864,75,false},
    {2093,75,false},
    {2489,75,false},
    {1975,75,false},
    {2217,75,false},
    {2637,75,false},
};

static const int detected_notes[][3]={
    {1975,75,false},
    {2673,250,true},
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

        State _state = IDLE;
        State _previousstate = _state;

        // Playback variables
        static int current_note = 0;
        static unsigned long note_start = 0;
        static unsigned long last_vibrato_update = 0;
        static bool playing_note = false;

        static const int (*current_song)[3] = nullptr;
        static int current_song_size = 0;

        void play_song(const int song[][3], int song_size, bool loop)
        {
            constexpr float VIBRATO_DEPTH = 15.0f;
            constexpr float VIBRATO_SPEED = 6.0f;
            constexpr unsigned long UPDATE_INTERVAL = 5;

            // Select a new song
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
                last_vibrato_update = now;
                playing_note = true;

                if (current_song[current_note][0] == 0)
                {
                    AX_BuzzerOFF();
                    return;
                }

                if (!current_song[current_note][2])
                {
                    AX_BuzzerON(
                        current_song[current_note][0],
                        current_song[current_note][1]
                    );
                    return;
                }
            }

            // Check duration
            if (now - note_start >= current_song[current_note][1])
            {
                AX_BuzzerOFF();
                current_note++;
                playing_note = false;
                return;
            }

            // Vibrato
            if (current_song[current_note][0] != 0 &&
                current_song[current_note][2] &&
                now - last_vibrato_update >= UPDATE_INTERVAL)
            {
                last_vibrato_update = now;

                float elapsed = (now - note_start) / 1000.0f;

                float modulation = sin(
                    2.0f * PI * VIBRATO_SPEED * elapsed
                );

                int frequency = current_song[current_note][0] +
                    (int)(VIBRATO_DEPTH * modulation);

                AX_BuzzerON(frequency, 10);
            }
        }
        void begin()
        {
            _state = TITLE;
            Serial.println("FEATURE READY : AX_BUZZER");
        }
        void update()
        {   
            switch (_state){
                case OFF:
                break;
                case IDLE:
                break;
                case TITLE:
                play_song(title_song_notes,120,true);
                break;
                case DETECTED:
                play_song(detected_notes,2,false);
                break;
                case READY:
                play_song(game_start_notes,19,false);
                break;
                case POINTS:
                play_song(points_notes,9,false);
                break;
                case FINISHED:
                play_song(game_over_notes,21,false);
                break;

            }
        }
    }
