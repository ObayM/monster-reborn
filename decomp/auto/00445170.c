#include "../decomp.h"

/* updates an effect phase, samples two values, scales them, and dispatches a positioned command */
GAME_FN(0x445170, THISCALL, uint32_t, Spark_Draw, (uint8_t *self, uint8_t *target)) {
    int32_t counter = (int32_t)(FIELD(uint32_t, self, 0x18) + 0x10u);
    FIELD(int32_t, self, 0x18) = counter;
    FIELD(uint8_t, self, 0x04) = counter < 0x100;

    int32_t diff = (int32_t)((uint32_t)counter - 0x80u);
    uint32_t absdiff = diff < 0 ? 0u - (uint32_t)diff : (uint32_t)diff;
    int32_t factor = (int32_t)((0x80u - absdiff) << 1);

    uint32_t obj1 = FIELD(uint32_t, self, 0x1c);
    uint32_t w, h;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj1, 0), 0x38), obj1, &w, &h);

    int32_t size[2];
    size[0] = (int32_t)(w * (uint32_t)factor) / 256;
    size[1] = (int32_t)(h * (uint32_t)factor) / 256;
    if (factor > 0xff) {
        factor = 0xff;
    }

    uint32_t y = FIELD(uint32_t, self, 0x14) - (uint32_t)(size[1] / 2);
    uint32_t vt2 = FIELD(uint32_t, target, 0);
    uint32_t x = FIELD(uint32_t, self, 0x10) - (uint32_t)(size[0] / 2);

    return CALL_THIS(FIELD(uint32_t, vt2, 0x10), target,
                     FIELD(uint32_t, self, 0x1c), x, y, factor, 0u, size, 0u);
}
