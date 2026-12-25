#include "../decomp.h"

/* releases a refcounted member, tears down a sub-object with a vector, then calls base destructors */
GAME_FN(0x456a50, THISCALL, uint32_t, Obj_Destroy_456a50, (uint8_t *self)) {
    uint32_t v = FIELD(uint32_t, self, 0xa0);
    if (v != 0) {
        uint8_t *p = (uint8_t *)(v - 1);
        uint8_t c = *p;
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, (uint32_t)(v - 1));
        } else {
            *p = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0xa0) = 0;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0x20) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x20, 0x7fffffff);

    uint32_t begin = FIELD(uint32_t, self, 0x80);
    uint32_t end   = FIELD(uint32_t, self, 0x84);
    for (uint32_t q = begin; q != end; q += 8) {
        CALL(Obj_ScalarDelete_40f0a0, (uint8_t *)q, 0);
    }
    FIELD(uint32_t, self, 0x84) = begin;

    uint32_t cur = FIELD(uint32_t, self, 0x80);
    for (; cur != begin; cur += 8) {
        CALL(Obj_ScalarDelete_40f0a0, (uint8_t *)cur, 0);
    }

    CALL(sub_54a2d0, FIELD(uint32_t, self, 0x80));
    FIELD(uint32_t, self, 0x80) = 0;
    FIELD(uint32_t, self, 0x84) = 0;
    FIELD(uint32_t, self, 0x88) = 0;

    CALL(sub_549630, self + 0x20);
    return CALL(sub_45cfe0, self);
}
