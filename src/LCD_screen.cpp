#include <Arduino.h>
#include <LiquidCrystal.h>

LiquidCrystal lcd(22, 23, 24, 25, 26, 27);


byte po_0x0a[8] = {
    0b00110,
    0b00110,
    0b00011,
    0b00100,
    0b01001,
    0b01010,
    0b10010,
    0b10001
};
byte po_0x1a[8] = {
    0b00100,
    0b11111,
    0b00000,
    0b00000,
    0b10001,
    0b11011,
    0b01010,
    0b10001
};
byte po_0x2a[8] = {
    0b01100,
    0b01100,
    0b11000,
    0b00100,
    0b10010,
    0b01010,
    0b01001,
    0b10001
};
byte po_1x0a[8] = {
    0b10000,
    0b01010,
    0b01001,
    0b00100,
    0b00011,
    0b00000,
    0b00000,
    0b00000
};
byte po_1x1a[8] = {
    0b11111,
    0b01110,
    0b00100,
    0b11111,
    0b00000,
    0b11111,
    0b00000,
    0b00000
};
byte po_1x2a[8] = {
    0b00001,
    0b01010,
    0b10010,
    0b00100,
    0b11000,
    0b00000,
    0b00000,
    0b00000
};

byte po_0x0b[8] = {
    0b00110,
    0b00110,
    0b00011,
    0b00100,
    0b01001,
    0b01010,
    0b10010,
    0b10001
};
byte po_0x1b[8] = {
    0b00100,
    0b11111,
    0b00000,
    0b00000,
    0b10001,
    0b01010,
    0b01010,
    0b10001
};
byte po_0x2b[8] = {
    0b01100,
    0b01100,
    0b11000,
    0b00100,
    0b10010,
    0b01010,
    0b01001,
    0b10001
};
byte po_1x0b[8] = {
    0b10000,
    0b10000,
    0b01000,
    0b01000,
    0b00100,
    0b00011,
    0b00000,
    0b00000
};
byte po_1x1b[8] = {
    0b11111,
    0b01110,
    0b10001,
    0b10001,
    0b01110,
    0b00000,
    0b11111,
    0b00000
};
byte po_1x2b[8] = {
    0b00001,
    0b00001,
    0b00010,
    0b00010,
    0b00100,
    0b11000,
    0b00000,
    0b00000
};

byte po_0x0c[8] = {
    0b00110,
    0b00110,
    0b00011,
    0b00100,
    0b01001,
    0b01011,
    0b10010,
    0b10001
};
byte po_0x1c[8] = {
    0b00100,
    0b11111,
    0b00000,
    0b00000,
    0b10001,
    0b01010,
    0b01010,
    0b10001
};
byte po_0x2c[8] = {
    0b01100,
    0b01100,
    0b11000,
    0b00100,
    0b10010,
    0b11010,
    0b01001,
    0b10001
};
byte po_1x0c[8] = {
    0b10000,
    0b01000,
    0b01000,
    0b00100,
    0b00011,
    0b00000,
    0b00000,
    0b00000
};
byte po_1x1c[8] = {
    0b11111,
    0b01110,
    0b00100,
    0b01110,
    0b10001,
    0b11111,
    0b00000,
    0b00000
};
byte po_1x2c[8] = {
    0b00001,
    0b00010,
    0b00010,
    0b00100,
    0b11000,
    0b00000,
    0b00000,
    0b00000
};

byte* frame_a[] = {
    po_0x0a, po_0x1a, po_0x2a,
    po_1x0a, po_1x1a, po_1x2a
};
byte* frame_b[] = {
    po_0x0b, po_0x1b, po_0x2b,
    po_1x0b, po_1x1b, po_1x2b
};
byte* frame_c[] = {
    po_0x0c, po_0x1c, po_0x2c,
    po_1x0c, po_1x1c, po_1x2c
};
int score = 0;

void setup() {
    Serial.begin(115200);  // Initialize serial communication

    lcd.begin(16, 4);
    lcd.clear();
}

void draw_image(
    int width,
    int height,
    byte* data[],
    int position_y,
    int position_x
) {
    int total = width * height;

    for (int i = 0; i < total; i++) {
        int slot = i;  // One CGRAM slot per glyph

        lcd.createChar(slot, data[i]);

        int x = position_x + (i % width);
        int y = position_y + (i / width);

        lcd.setCursor(x, y);
        lcd.write(byte(slot));
    }
}
void loop() {
    if (millis() % 3000 == 0){
    draw_image(3, 2, frame_a, 0, 6);
    } 
    else if (millis() % 2000 == 0)
    {
    draw_image(3, 2, frame_b, 0, 6);
    }
    else if (millis() % 1000 == 0)
    {
    draw_image(3, 2, frame_c, 0, 6);
    }

    lcd.setCursor(4, 2);
    lcd.write("SCORE :");
    lcd.setCursor(6, 3);
    lcd.print(score);
    score ++;
}

