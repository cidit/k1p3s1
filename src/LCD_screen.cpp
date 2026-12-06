#include <Arduino.h>
#include <LiquidCrystal.h>

LiquidCrystal lcd(22, 23, 24, 25, 26, 27);

#pragma region gameplay_data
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
#pragma endregion gameplay_data

#pragma region title_screen_Data
byte cloud_2xa[] = {
  B00000,
  B10000,
  B01000,
  B01100,
  B10010,
  B00001,
  B00001,
  B11110
};
byte cloud_2xb[] = {
  B00000,
  B00000,
  B10000,
  B11000,
  B00100,
  B00010,
  B00010,
  B11100
};
byte cloud_2xc[] = {
  B00000,
  B00000,
  B00000,
  B10000,
  B01000,
  B00100,
  B00100,
  B11000
};
byte cloud_2xd[] = {
  B00000,
  B00000,
  B00000,
  B00000,
  B10000,
  B01000,
  B01000,
  B10000
};
byte cloud_2xe[] = {
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B10000,
  B10000,
  B00000
};
byte cloud_2xf[] = {
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000
};
byte cloud_1xa[] = {
  B00001,
  B00010,
  B01100,
  B10010,
  B10000,
  B01000,
  B01111,
  B00000
};
byte cloud_1xb[] = {
  B00011,
  B00100,
  B11000,
  B00100,
  B00000,
  B10000,
  B11111,
  B00000
};
byte cloud_1xc[] = {
  B00111,
  B01000,
  B10000,
  B01000,
  B00001,
  B00000,
  B11111,
  B00000
};
byte cloud_1xd[] = {
  B01110,
  B10001,
  B00001,
  B10001,
  B00010,
  B00000,
  B11111,
  B00000
};
byte cloud_1xe[] = {
  B11100,
  B10010,
  B00011,
  B00010,
  B00100,
  B00000,
  B11111,
  B00000
};
byte cloud_1xf[] = {
  B11000,
  B00100,
  B00110,
  B00101,
  B01000,
  B00000,
  B11111,
  B00000
};
byte cloud_0xa[] = {
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000
};
byte cloud_0xb[] = {
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000
};
byte cloud_0xc[] = {
  B00000,
  B00000,
  B00000,
  B00000,
  B00001,
  B00001,
  B00000,
  B00000
};
byte cloud_0xd[] = {
  B00000,
  B00000,
  B00000,
  B00001,
  B00010,
  B00010,
  B00001,
  B00001
};
byte cloud_0xe[] = {
  B00000,
  B00000,
  B00000,
  B00011,
  B00100,
  B00100,
  B00010,
  B00011
};
byte cloud_0xf[] = {
  B00000,
  B00000,
  B00001,
  B00110,
  B01001,
  B01000,
  B00100,
  B00111
};

#pragma endregion title_screen_Data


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
    Serial.println("CACA");
    lcd.setCursor(5, 0);
    lcd.createChar(0, cloud_2xa);
    lcd.write(byte(0));
    lcd.setCursor(4, 0);
    lcd.createChar(1, cloud_1xa);
    lcd.write(byte(1));
    lcd.setCursor(3, 0);
    lcd.createChar(2, cloud_0xa);
    lcd.write(byte(2));
    delay(500);
    lcd.setCursor(5, 0);
    lcd.createChar(0, cloud_2xb);
    lcd.write(byte(0));
    lcd.setCursor(4, 0);
    lcd.createChar(1, cloud_1xb);
    lcd.write(byte(1));
    lcd.setCursor(3, 0);
    lcd.createChar(2, cloud_0xb);
    lcd.write(byte(2));
    delay(500);
    lcd.setCursor(5, 0);
    lcd.createChar(0, cloud_2xc);
    lcd.write(byte(0));
    lcd.setCursor(4, 0);
    lcd.createChar(1, cloud_1xc);
    lcd.write(byte(1));
    lcd.setCursor(3, 0);
    lcd.createChar(2, cloud_0xc);
    lcd.write(byte(2));
    delay(500);
    lcd.setCursor(5, 0);
    lcd.createChar(0, cloud_2xd);
    lcd.write(byte(0));
    lcd.setCursor(4, 0);
    lcd.createChar(1, cloud_1xd);
    lcd.write(byte(1));
    lcd.setCursor(3, 0);
    lcd.createChar(2, cloud_0xd);
    lcd.write(byte(2));
    delay(500);
    lcd.setCursor(5, 0);
    lcd.createChar(0, cloud_2xe);
    lcd.write(byte(0));
    lcd.setCursor(4, 0);
    lcd.createChar(1, cloud_1xe);
    lcd.write(byte(1));
    lcd.setCursor(3, 0);
    lcd.createChar(2, cloud_0xe);
    lcd.write(byte(2));
    delay(500);
    lcd.setCursor(5, 0);
    lcd.createChar(0, cloud_2xf);
    lcd.write(byte(0));
    lcd.setCursor(4, 0);
    lcd.createChar(1, cloud_1xf);
    lcd.write(byte(1));
    lcd.setCursor(3, 0);
    lcd.createChar(2, cloud_0xf);
    lcd.write(byte(2));
    delay(500);
}

