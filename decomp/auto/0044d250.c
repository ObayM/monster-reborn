#include "../decomp.h"

static void Release_Ref_44d250(uint32_t p) {
    if (p != 0) {
        uint8_t *b = (uint8_t *)(p - 1);
        uint8_t c = *b;
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, b);
        } else {
            *b = (uint8_t)(c - 1);
        }
    }
}

/* Destroys the two embedded sub-objects, releasing ref-counted buffers and clearing their vectors. */
GAME_FN(0x44d250, THISCALL, uint32_t, Composite_Destroy, (uint8_t *self)) {
    uint8_t *base1 = self + 0xb8;
    uint8_t *base2 = self + 0x20;
    uint8_t *vec;
    uint32_t first, last, ptr;

    Release_Ref_44d250(FIELD(uint32_t, self, 0x138));
    FIELD(uint32_t, base1, 0x80) = 0;
    FIELD(uint32_t, base1, 0x84) = 0;
    FIELD(uint32_t, base1, 0x88) = 0;
    FIELD(uint32_t, base1, 0x00) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (uint32_t)base1, 0x7fffffff);

    first = FIELD(uint32_t, base1, 0x60);
    last = FIELD(uint32_t, base1, 0x64);
    vec = base1 + 0x5c;
    CALL(Vec_Erase, (uint32_t)vec, first, last);
    CALL(OwnVec_Clear, (uint32_t)vec);
    CALL(sub_549630, (uint32_t)base1);

    Release_Ref_44d250(FIELD(uint32_t, self, 0xa0));
    FIELD(uint32_t, base2, 0x80) = 0;
    FIELD(uint32_t, base2, 0x84) = 0;
    FIELD(uint32_t, base2, 0x88) = 0;
    FIELD(uint32_t, base2, 0x00) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (uint32_t)base2, 0x7fffffff);

    vec = base2 + 0x5c;
    first = FIELD(uint32_t, base2, 0x60);
    last = FIELD(uint32_t, base2, 0x64);
    CALL(Vec_Erase, (uint32_t)vec, first, last);

    first = FIELD(uint32_t, vec, 0x04);
    last = FIELD(uint32_t, vec, 0x08);
    CALL(Range_DestroyObjects, first, last);

    ptr = FIELD(uint32_t, vec, 0x04);
    CALL(sub_54a2d0, ptr);
    FIELD(uint32_t, vec, 0x04) = 0;
    FIELD(uint32_t, vec, 0x08) = 0;
    FIELD(uint32_t, vec, 0x0c) = 0;

    CALL(sub_549630, (uint32_t)base2);
    CALL(sub_45cfe0, (uint32_t)(self + 0x10));
    return CALL(sub_45cfe0, (uint32_t)self);
}
