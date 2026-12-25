#include "../decomp.h"

/* saturating per-channel subtraction of two 5-5-5 packed colors */
GAME_FN(0x51ea40, THISCALL, uint16_t *, Color555_SubSat, (uint16_t *self, uint16_t *other)) {
    uint32_t otherPixel = *other;
    uint32_t selfPixel = *self;

    uint16_t red = (uint16_t)(((selfPixel >> 7) & 0xf8) - ((otherPixel >> 7) & 0xf8));
    if (red > 0xff) red = 0;

    uint16_t green = (uint16_t)(((selfPixel >> 2) & 0xf8) - ((otherPixel >> 2) & 0xf8));
    if (green > 0xff) green = 0;

    uint16_t blue = (uint16_t)(((uint8_t)((uint8_t)selfPixel << 3)) - ((uint8_t)((uint8_t)otherPixel << 3)));
    if (blue > 0xff) blue = 0;

    uint32_t redField = red & 0xf8;
    uint32_t greenField = green & 0xf8;
    uint32_t blueField = blue >> 3;

    *self = (uint16_t)(((((redField << 5) | greenField) << 2) | blueField) & 0xffff);
    return self;
}
