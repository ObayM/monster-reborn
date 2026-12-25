#include "../decomp.h"

/* stores configuration fields, runs three virtual helpers, and derives two state values */
GAME_FN(0x475460, THISCALL, uint32_t, NewBadge_SetAnimation,
        (void *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6)) {
    uint32_t edi = FIELD(uint32_t, self, 0x20);
    uint32_t div = a2;

    FIELD(uint32_t, self, 0x3c) = a3;
    FIELD(uint32_t, self, 0x38) = a3;
    FIELD(uint32_t, self, 0x24) = a5;
    FIELD(uint32_t, self, 0x34) = a2;
    FIELD(uint32_t, self, 0x2c) = a1;
    FIELD(uint32_t, self, 0x30) = a6;
    FIELD(uint32_t, self, 0x40) = a4;

    uint32_t objA = FIELD(uint32_t, edi, 0x50);
    a3 = a1;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, objA, 0), 0), objA, &a3);

    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 8), edi, a3, 0xffffffffu);

    FIELD(uint32_t, FIELD(uint32_t, edi, 0x28), a3 * 4) = 0;

    uint32_t item = FIELD(uint32_t, FIELD(uint32_t, edi, 0x60), a3 * 8 + 4);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, item, 0), 0x38), item, &a5, &a2);

    FIELD(uint32_t, self, 0xcc) = a5;
    int32_t quotient = (int32_t)a2 / (int32_t)div;
    FIELD(uint32_t, self, 0xd0) = (uint32_t)quotient;
    return (uint32_t)quotient;
}
