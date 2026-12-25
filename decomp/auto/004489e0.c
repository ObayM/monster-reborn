#include "../decomp.h"

/* releases the refcounted string at this+0x9c and tears down the sub-object at this+0x1c */
GAME_FN(0x4489e0, THISCALL, uint32_t, sub_4489e0, (uint32_t *self)) {
    uint32_t *sub = (uint32_t *)((uint8_t *)self + 0x1c); /* esi */
    uint32_t p = FIELD(uint32_t, self, 0x9c);

    if (p != 0) {
        uint8_t r = *(uint8_t *)(p - 1);
        if (r == 0 || r == 0xff) {
            CALL(sub_54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(r - 1);
        }
    }
    FIELD(uint32_t, self, 0x9c) = 0;
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0x1c) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), sub, 0x7fffffff);

    {
        uint32_t begin = FIELD(uint32_t, self, 0x7c);
        uint32_t end = FIELD(uint32_t, self, 0x80);
        uint32_t it;

        for (it = begin; it != end; it += 8)
            CALL(Obj_ScalarDelete_40f0a0, (uint8_t *)it, 0);
        FIELD(uint32_t, self, 0x80) = begin;

        it = FIELD(uint32_t, self, 0x7c);
        while (it != begin) {
            CALL(Obj_ScalarDelete_40f0a0, (uint8_t *)it, 0);
            it += 8;
        }

        CALL(sub_54a2d0, FIELD(uint32_t, self, 0x7c));
        FIELD(uint32_t, self, 0x7c) = 0;
        FIELD(uint32_t, self, 0x80) = 0;
        FIELD(uint32_t, self, 0x84) = 0;
    }

    CALL(sub_549630, sub);
    return CALL(sub_45cfe0, self);
}
