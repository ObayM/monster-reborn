#include "../decomp.h"

/* draws a number as digit sprites (with optional sign glyph) via the target's vtable[2] draw call, with a vertical arc effect driven by param_6; returns the final x */
GAME_FN(0x4806f0, THISCALL, int32_t, NumberFont_DrawBouncing, (void *self, uint32_t *obj, int32_t x, int32_t y, int32_t num, int32_t anim, uint32_t flag, int32_t step_x)) {
    int32_t digits[12];
    int32_t rect[4];
    int32_t n, absv, w, h, step, i;
    int32_t *dp;
    int32_t a, b;
    uint32_t sgn;
    uint32_t src;

    if (anim < 1) {
        return x;
    }
    if (anim >= 0x100) {
        return (int32_t)CALL_FAST(AT_NumberFont_Draw, self, obj, obj, x, y, num, flag, step_x);
    }
    sgn = (uint32_t)(num >> 31);
    absv = (int32_t)(((uint32_t)num ^ sgn) - sgn);
    n = 0;
    do {
        digits[n++] = absv % 10;
        absv = absv / 10;
    } while (absv != 0);

    if (FIELD(int32_t, self, 8) >= 0xc) {
        if (num < 0) {
            digits[n] = 0xb;
            n++;
        } else if ((uint8_t)flag != 0) {
            digits[n] = 10;
            n++;
        }
    }
    w = (int32_t)CALL(NumberFont_GetDigitWidth, self);
    h = (int32_t)CALL(NumberFont_GetHeight, self);
    if (step_x == 0) {
        step_x = w;
    }
    src = FIELD(uint32_t, self, 4) + 0x18;
    rect[0] = FIELD(int32_t, src, 0);
    rect[1] = FIELD(int32_t, src, 4);
    rect[2] = FIELD(int32_t, src, 8);
    rect[3] = FIELD(int32_t, src, 0xc);
    if (n > 1) {
        step = 0x40 / (n - 1);
    } else {
        step = 0;
    }
    if (n <= 0) {
        return x;
    }
    dp = digits;
    a = anim * 4 - 0x80;
    b = anim * 2 - 0x80;
    i = n;
    for (;;) {
        int32_t yy;
        x -= step_x;
        rect[0] = *dp * w;
        rect[2] = rect[0] + w;
        if (anim >= 0) {
            uint32_t fn = ((uint32_t *)*obj)[2];
            if (anim < 0x80) {
                int32_t s = GAME_VAR(int32_t, ADDR(Math_Cosines) + (uint32_t)(b & 0x1ff) * 4);
                yy = y - ((s * h) >> 16);
            } else if (anim < 0xc0) {
                int32_t s = GAME_VAR(int32_t, ADDR(Math_Cosines) + (uint32_t)(a & 0x1ff) * 4);
                int32_t q = (h + ((h >> 31) & 3)) >> 2;
                yy = y - ((s * q) >> 16);
            } else {
                yy = y;
            }
            CALL_THIS(fn, obj, FIELD(uint32_t, self, 4), x, yy, rect, 0, 0);
        }
        b += -step * 2;
        a += -step * 4;
        anim -= step;
        dp++;
        i--;
        if (i == 0) {
            break;
        }
    }
    return x;
}
