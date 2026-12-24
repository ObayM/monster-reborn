#include "../decomp.h"

static uint32_t sar8_445170(uint32_t v) {
    return (v >> 8) | ((v & 0x80000000u) ? 0xff000000u : 0u);
}

static uint32_t half_trunc_445170(uint32_t v) {
    uint32_t sign = (v & 0x80000000u) ? 0xffffffffu : 0u;
    uint32_t adj = v - sign;
    return (adj >> 1) | ((adj & 0x80000000u) ? 0x80000000u : 0u);
}

static uint32_t scale_445170(uint32_t v, uint32_t factor) {
    uint32_t p = v * factor;
    if (p & 0x80000000u) {
        p += 0xffu;
    }
    return sar8_445170(p);
}

/* updates an effect phase, samples two values, scales them, and dispatches a positioned command */
GAME_FN(0x445170, THISCALL, uint32_t, sub_445170, (uint8_t *self, uint8_t *unusedTarget)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t counter = FIELD(uint32_t, self, 0x18) + 0x10u;
    FIELD(uint32_t, self, 0x18) = counter;
    FIELD(uint8_t, self, 0x04) =
        ((counter & 0x80000000u) != 0u || counter < 0x100u) ? (uint8_t)1 : (uint8_t)0;

    uint32_t diff = counter - 0x80u;
    uint32_t absdiff = (diff & 0x80000000u) ? (0u - diff) : diff;
    uint32_t factor = (0x80u - absdiff) << 1;

    uint8_t *obj1 = (uint8_t *)FIELD(uint32_t, self, 0x1c);
    uint8_t *vt1 = (uint8_t *)FIELD(uint32_t, obj1, 0);
    CALL_THIS(FIELD(uint32_t, vt1, 0x38), obj1, frame + 0x10, frame + 0x14);

    uint32_t q1 = scale_445170(FIELD(uint32_t, frame, 0x10), factor);
    uint32_t q2 = scale_445170(FIELD(uint32_t, frame, 0x14), factor);
    FIELD(uint32_t, frame, 0x18) = q1;
    FIELD(uint32_t, frame, 0x1c) = q2;

    if ((factor & 0x80000000u) == 0u && factor > 0xffu) {
        factor = 0xffu;
    }

    uint8_t *target = (uint8_t *)FIELD(uint32_t, frame, 0x24);
    uint32_t y = FIELD(uint32_t, self, 0x14) - half_trunc_445170(q2);
    uint32_t x = FIELD(uint32_t, self, 0x10) - half_trunc_445170(q1);
    uint8_t *vt2 = (uint8_t *)FIELD(uint32_t, target, 0);
    uint32_t objNow = FIELD(uint32_t, self, 0x1c);

    return CALL_THIS(FIELD(uint32_t, vt2, 0x10), target,
                     objNow, x, y, factor, 0u, frame + 0x18, 0u);
}
