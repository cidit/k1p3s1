#include <Arduino.h>
#include <LiquidCrystal.h>

LiquidCrystal lcd(22, 23, 24, 25, 26, 27);
byte po_0x0a[8]={
    0b00000,
    0b00000,
    0b00000,
    0b00000,
    0b01100,
    0b11111,
    0b10011,
    0b11001
};
byte po_0x0b[8]={
    0b00000,
    0b00000,
    0b00000,
    0b00000,
    0b01100,
    0b11111,
    0b10111,
    0b11101
};
byte po_0x1a[8]={
    0b00000,
    0b00000,
    0b00000,
    0b00000,
    0b00000,
    0b00011,
    0b10111,
    0b00010};
byte po_0x1b[8]={
    0b00001,
    0b00000,
    0b00001,
    0b00000,
    0b01001,
    0b01111,
    0b11111,
    0b00110};
byte po_0x2a[8]={
    0b00000,
    0b00000,
    0b00000,
    0b00000,
    0b11000,
    0b11100,
    0b00100,
    0b01100
    };
byte po_0x2b[8]={
    0b10000,
    0b11100,
    0b11100,
    0b00000,
    0b11110,
    0b11110,
    0b10111,
    0b11111
};
byte po_1x0a[8]={
    0b01110,
0b00001,
0b00100,
0b00010,
0b00001,
0b00000,
0b00000,
0b00000
};
byte po_1x0b[8]={
    0b01110,
0b00011,
0b11101,
0b11110,
0b11001,
0b11100,
0b11110,
0b01111};
byte po_1x1a[8]={
    0b00001,
0b00010,
0b11100,
0b01001,
0b11110,
0b00000,
0b00000,
0b00000};
byte po_1x1b[8]={
    0b00011,
0b00111,
0b11111,
0b01011,
0b11111,
0b00000,
0b00001,
0b10111};
byte po_1x2a[8]={
    0b11000,
0b00000,
0b10000,
0b00000,
0b00000,
0b00000,
0b00000,
0b00000};
byte po_1x2b[8]={
    0b11111,
    0b11111,
    0b11111,
    0b11111,
    0b11110,
    0b11110,
    0b11100,
    0b11000};
byte decor1[8]={
    0b00100,
    0b11111,
    0b10001,
    0b10001,
    0b10001,
    0b11111,
    0b00001,
    0b00111
};
byte decor2[8]={
    0b00100,
    0b11111,
    0b10001,
    0b10001,
    0b10001,
    0b11111,
    0b10000,
    0b11100
};
byte* frame_a[] = {
    po_0x0a, po_0x1a, po_0x2a,
    po_1x0a, po_1x1a, po_1x2a
};
byte* frame_b[] = {
    po_0x0b, po_0x1b, po_0x2b,
    po_1x0b, po_1x1b, po_1x2b
};
int score = 0;

void setup() {
    Serial.begin(115200);  // Initialize serial communication

    lcd.begin(16, 4);
    lcd.createChar(6, decor1);
    lcd.createChar(7, decor2);
    lcd.setCursor(0, 0);
    lcd.write(byte(6));
    lcd.setCursor(0, 1);
    lcd.write(byte(7));
    lcd.setCursor(0, 2);
    lcd.write(byte(6));
    lcd.setCursor(0, 3);
    lcd.write(byte(7));
    lcd.setCursor(14, 0);
    lcd.write(byte(6));
    lcd.setCursor(14, 1);
    lcd.write(byte(7));
    lcd.setCursor(14, 2);
    lcd.write(byte(6));
    lcd.setCursor(14, 3);
    lcd.write(byte(7));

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
    draw_image(3, 2, frame_a, 0, 6);
    delay(1.5*21.3);

    draw_image(3, 2, frame_b, 0, 6);
    delay(21.3);

    lcd.setCursor(4, 2);
    lcd.write("SCORE :");
    lcd.setCursor(6, 3);
    lcd.print(score);
    score ++;
}

