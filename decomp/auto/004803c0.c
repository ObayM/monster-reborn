#include "../decomp.h"

/* draws a number's digits right to left via the target's vtable[2] draw call, with optional minus/plus sign glyph */
GAME_FN(0x4803c0, THISCALL, int32_t, NumberFont_Draw, (uint32_t self, uint32_t *target, int32_t x, uint32_t arg4, int32_t value, uint32_t plus, int32_t step)) {
    int32_t rect[4];
    uint32_t inner = FIELD(uint32_t, self, 4);
    int32_t n = (value ^ (value >> 31)) - (value >> 31);
    int32_t w;
    uint32_t fn;

    rect[0] = FIELD(int32_t, inner, 0x18);
    rect[1] = FIELD(int32_t, inner, 0x1c);
    rect[2] = FIELD(int32_t, inner, 0x20);
    rect[3] = FIELD(int32_t, inner, 0x24);
    w = (int32_t)CALL(NumberFont_GetDigitWidth, self);
    if (step == 0) step = w;
    do {
        x = x - step;
        rect[0] = (n % 10) * w;
        rect[2] = rect[0] + w;
        fn = ((uint32_t *)*target)[2];
        CALL_THIS(fn, target, FIELD(uint32_t, self, 4), (uint32_t)x, arg4, (uint32_t)rect, 0, 0);
        n = n / 10;
    } while (n != 0);
    if (FIELD(int32_t, self, 8) >= 0xc) {
        if (value < 0) {
            rect[0] = w * 11;
            rect[2] = w * 12;
            x = x - step;
            fn = ((uint32_t *)*target)[2];
            CALL_THIS(fn, target, FIELD(uint32_t, self, 4), (uint32_t)x, arg4, (uint32_t)rect, 0, 0);
            return x;
        }
        if ((plus & 0xff) != 0) {
            rect[0] = w * 10;
            rect[2] = w * 11;
            x = x - step;
            fn = ((uint32_t *)*target)[2];
            CALL_THIS(fn, target, FIELD(uint32_t, self, 4), (uint32_t)x, arg4, (uint32_t)rect, 0, 0);
        }
    }
    return x;
}
