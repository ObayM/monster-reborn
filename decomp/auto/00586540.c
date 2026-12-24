#include "../decomp.h"

/* checks a 2x5 grid of positions on an object, packs the hits into a bitmask, and feeds it back */
GAME_FN(0x586540, CDECLCALL, uint32_t, sub_586540, (uint32_t param_1)) {
    uint32_t mask = 0;
    uint32_t shift = 0;
    uint32_t row = 0;
    uint32_t r;

    if (*(uint8_t *)(param_1 + 4) & 4) {
        return param_1 & 0xffff0000u;
    }
    do {
        uint32_t col;
        uint8_t row_byte = (uint8_t)row;
        for (col = 0; col < 5; col++) {
            uint32_t arg2 = ((col & 0xffu) << 8) | (uint32_t)row_byte;
            if (CALL_CDECL(0x57aaa0, param_1, arg2) != 0) {
                mask |= 1u << ((shift + col) & 31u);
            }
        }
        shift += 0x10;
        row++;
    } while (shift < 0x20);
    r = CALL_CDECL(0x576940, param_1, mask);
    return r & 0xffff0000u;
}
