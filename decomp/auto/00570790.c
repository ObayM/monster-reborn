#include "../decomp.h"

/* clears or handles a card slot/zone entry depending on zone index p2 (0xb-0xf special cases) */
GAME_FN(0x570790, CDECLCALL, void, sub_570790, (uint32_t p1, uint32_t p2, int32_t p3)) {
    uint32_t r = CALL(sub_5700f0, p1, p2, p3);
    int32_t idx;
    uint32_t v;
    uint32_t addr;

    switch (p2) {
    case 0xb:
        CALL(sub_56cfc0, p1, p3);
        CALL(List_RemoveEmpty, p1);
        return;
    case 0xc:
        CALL(Array_RemoveMatch, p1, r);
        return;
    case 0xd:
        CALL(Table_FindAndRemove, p1, r);
        return;
    case 0xe:
        CALL(sub_56c870, p1, r);
        CALL(sub_56ad50, r);
        return;
    case 0xf:
        CALL(Table_Lookup_56cd20, p1, r);
        return;
    default:
        break;
    }

    idx = (int32_t)(p2 + (uint32_t)p3);
    if (idx <= 0xa) {
        CALL(Board_RemoveMatching, p1, idx);
        addr = 0xa55d74 + (uint32_t)idx * 0x90 + (p1 & 1) * 0xd44;
        CALL(MemZero_5bddf0, addr, 0x90);
        GAME_VAR(uint32_t, 0xa577f0) = GAME_VAR(uint32_t, 0xa577f0) &
            ~(1u << (((p1 << 4) + p2 + (uint32_t)p3) & 31));
        return;
    }

    v = GAME_VAR(uint32_t, 0xa57840) & 0xffff;
    if (p1 == (v & 1) && p2 == ((v >> 8) & 7)) {
        addr = 0xa57864;
    } else {
        addr = 0xa578f4;
    }
    CALL(MemZero_5bddf0, addr, 0x90);
}
