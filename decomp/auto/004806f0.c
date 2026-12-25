#include "../decomp.h"

/* draws a number as digit sprites, right to left, rising in a vertical arc while anim runs down from 0xff */
GAME_FN(0x4806f0, THISCALL, int32_t, NumberFont_DrawBouncing, (void *self, uint32_t *target, int32_t x, int32_t y, int32_t num, int32_t anim, uint32_t plus, int32_t step_x)) {
    int32_t digits[12];
    int32_t rect[4];
    int32_t count, value, width, height, angle_step, i, angle, steep_angle;
    int32_t *digit;
    uint32_t sign;
    uint32_t glyph;

    if (anim < 1) {
        return x;
    }
    if (anim >= 0x100) {
        return (int32_t)CALL_FAST(AT_NumberFont_Draw, self, target, target, x, y, num, plus, step_x);
    }

    sign = (uint32_t)(num >> 31);
    value = (int32_t)(((uint32_t)num ^ sign) - sign);
    count = 0;
    do {
        digits[count++] = value % 10;
        value /= 10;
    } while (value != 0);

    /* the 12 glyph font also has a minus and a plus after the digits */
    if (FIELD(int32_t, self, 8) >= 0xc) {
        if (num < 0) {
            digits[count++] = 11;
        } else if ((uint8_t)plus != 0) {
            digits[count++] = 10;
        }
    }

    width = (int32_t)CALL(NumberFont_GetDigitWidth, self);
    height = (int32_t)CALL(NumberFont_GetHeight, self);
    if (step_x == 0) {
        step_x = width;
    }

    glyph = FIELD(uint32_t, self, 4) + 0x18;
    rect[0] = FIELD(int32_t, glyph, 0);
    rect[1] = FIELD(int32_t, glyph, 4);
    rect[2] = FIELD(int32_t, glyph, 8);
    rect[3] = FIELD(int32_t, glyph, 0xc);

    if (count > 1) {
        angle_step = 0x40 / (count - 1);
    } else {
        angle_step = 0;
    }
    if (count <= 0) {
        return x;
    }

    digit = digits;
    angle = anim * 2 - 0x80;
    steep_angle = anim * 4 - 0x80;
    i = count;
    for (;;) {
        int32_t yy;
        x -= step_x;
        rect[0] = *digit * width;
        rect[2] = rect[0] + width;
        if (anim >= 0) {
            uint32_t draw_fn = ((uint32_t *)*target)[2];
            if (anim < 0x80) {
                int32_t rise = GAME_VAR(int32_t, ADDR(Math_Cosines) + (uint32_t)(angle & 0x1ff) * 4);
                yy = y - ((rise * height) >> 16);
            } else if (anim < 0xc0) {
                int32_t rise = GAME_VAR(int32_t, ADDR(Math_Cosines) + (uint32_t)(steep_angle & 0x1ff) * 4);
                int32_t quarter = (height + ((height >> 31) & 3)) >> 2;
                yy = y - ((rise * quarter) >> 16);
            } else {
                yy = y;
            }
            CALL_THIS(draw_fn, target, FIELD(uint32_t, self, 4), x, yy, rect, 0, 0);
        }
        angle -= angle_step * 2;
        steep_angle -= angle_step * 4;
        anim -= angle_step;
        digit++;
        i--;
        if (i == 0) {
            break;
        }
    }
    return x;
}
