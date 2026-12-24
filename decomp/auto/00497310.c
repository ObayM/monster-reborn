#include "../decomp.h"

/* masks a run of 24-bit entries (low 24 bits kept) for count = [a+0xc] * [b+8] */
GAME_FN(0x497310, THISCALL, uint32_t, MaskBuffer_497310, (uint32_t self)) {
    uint32_t *p = (uint32_t *)CALL_THIS(0x497810, self);
    uint32_t a = CALL_THIS(0x496c00, self);
    uint32_t b = CALL_THIS(0x496c00, self);
    uint32_t count = FIELD(uint32_t, (void *)a, 0xc) * FIELD(uint32_t, (void *)b, 0x8);

    while (count != 0) {
        *p = *p & 0x00ffffffu;
        p++;
        count--;
    }
    return 0;
}
