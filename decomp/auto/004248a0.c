#include "../decomp.h"

#define VCALL_(o, idx) (((uint32_t *)*(uint32_t *)(o))[(idx)])

/* sets up two 800x600 sub-objects on a2 and draws/clears a1 depending on a4 and a5 */
GAME_FN(0x4248a0, CDECLCALL, uint32_t, Transition_DrawProgress, (uint32_t a1, uint32_t a2, uint32_t a3, int32_t a4, uint32_t a5)) {
    uint32_t rect[4];
    uint32_t a, b, p, r;
    uint32_t chr = a5 & 0xff;

    if (FIELD(uint32_t, a2, 0x18) == 0) {
        r = CALL(Surface_MakeNew);
        p = a2 + 0x14;
        CALL_THIS(VCALL_(p, 1), p);
        if (r != 0) {
            FIELD(uint32_t, p, 4) = r;
            FIELD(uint32_t, p, 0xc) = p;
            FIELD(uint32_t, p, 8) = p;
        }
        CALL_THIS(VCALL_(FIELD(uint32_t, a2, 0x18), 0x68 / 4), FIELD(uint32_t, a2, 0x18), 0x320, 0x258, 0);
        FIELD(uint8_t, FIELD(uint32_t, a2, 0x18), 0x7a) = 1;
    }
    a = FIELD(uint32_t, a2, 0x18);
    if (FIELD(uint32_t, a2, 0x28) == 0) {
        r = CALL(Surface_MakeNew);
        p = a2 + 0x24;
        CALL_THIS(VCALL_(p, 1), p);
        if (r != 0) {
            FIELD(uint32_t, p, 4) = r;
            FIELD(uint32_t, p, 0xc) = p;
            FIELD(uint32_t, p, 8) = p;
        }
        CALL_THIS(VCALL_(FIELD(uint32_t, a2, 0x28), 0x68 / 4), FIELD(uint32_t, a2, 0x28), 0x320, 0x258, 0);
        FIELD(uint8_t, FIELD(uint32_t, a2, 0x28), 0x7a) = 1;
    }
    b = FIELD(uint32_t, a2, 0x28);

    if (a4 <= 0) {
        if (chr != 0) {
            CALL_THIS(VCALL_(a, 0x44 / 4), a, 0);
        }
        return CALL_THIS(VCALL_(a1, 0x44 / 4), a1, 0);
    }
    if (a4 >= 0x100) {
        if (chr != 0) {
            CALL_THIS(VCALL_(a, 3), a, a3, 0, 0, 0, 0, 0);
        }
        return CALL_THIS(VCALL_(a1, 3), a1, a3, 0, 0, 0, 0, 0);
    }
    if (chr == 0) {
        rect[0] = 0;
        rect[1] = 0;
        rect[2] = 0x320;
        rect[3] = 0x12c;
        CALL_THIS(VCALL_(b, 3), b, a3, 0, 0, 0, 0, 0);
        CALL(Surface_FadeRect, b, (uint32_t)a4, (uint32_t)rect);
    } else {
        rect[0] = 0;
        rect[1] = 0x12c;
        rect[2] = 0x320;
        rect[3] = 0x258;
        CALL(Surface_FadeRect, b, (uint32_t)a4, (uint32_t)rect);
        CALL_THIS(VCALL_(a, 3), a, b, 0, 0, 0, 0, 0);
    }
    return CALL_THIS(VCALL_(a1, 3), a1, a, 0, 0, 0, 0, 0);
}
