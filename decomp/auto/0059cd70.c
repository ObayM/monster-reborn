#include "../decomp.h"

/* checks 0x402 setup, builds a mask of slots where Place_HasMark is nonzero, then calls Event_Post_5b9170 and 0x577bf0 for those slots */
GAME_FN(0x59cd70, CDECLCALL, uint32_t, sub_59cd70, (void)) {
    uint32_t mask, i, j, off, k, side, other, flag, idx;
    uint32_t arg;

    if (CALL(Field_CountActiveBoth, 0x402) == 0)
        return 0;

    mask = 0;
    off = 0;
    for (i = 0; (int32_t)off < 0x20; i++) {
        for (j = 0; (int32_t)j < 5; j++) {
            if (CALL(Place_HasMark, i, j, 0x3f0) != 0)
                mask |= 1u << ((off + j) & 31);
        }
        off += 0x10;
    }
    if (mask == 0)
        return 0;

    arg = (uint32_t)(uint16_t)(GAME_VAR(uint16_t, 0xa577fa) << 15) | 0x1e;
    CALL(Event_Post_5b9170, arg, 0x402, 1, 0);

    for (k = 0; (int32_t)k < 2; k++) {
        side = (GAME_VAR(uint8_t, 0xa577fa) & 1) ^ k;
        other = 1 - side;
        flag = ((int32_t)CALL(Field_CountActive, other, 0x402) > 0) ? 1 : 0;
        idx = side << 4;
        for (j = 0; (int32_t)j < 5; j++) {
            if (mask & (1u << (idx & 31))) {
                uint32_t id = CALL(Card_FromKind, 0x402) & 0xffff;
                CALL(sub_577bf0, side, j, flag, id);
            }
            idx++;
        }
    }
    return 1;
}
