#include "../decomp.h"

/* clears or handles a card slot/zone entry depending on zone index p2 (0xb-0xf special cases) */
GAME_FN(0x570790, CDECLCALL, void, sub_570790_570790, (uint32_t p1, uint32_t p2, int32_t p3)) {
    uint32_t r = CALL_CDECL(0x5700f0, p1, p2, p3);
    int32_t idx;
    uint32_t v;
    uint32_t addr;

    switch (p2) {
    case 0xb:
        CALL_CDECL(0x56cfc0, p1, p3);
        CALL_CDECL(0x56d190, p1);
        return;
    case 0xc:
        CALL_CDECL(0x569200, p1, r);
        return;
    case 0xd:
        CALL_CDECL(0x5690d0, p1, r);
        return;
    case 0xe:
        CALL_CDECL(0x56c870, p1, r);
        CALL_CDECL(0x56ad50, r);
        return;
    case 0xf:
        CALL_CDECL(0x56cd20, p1, r);
        return;
    default:
        break;
    }

    idx = (int32_t)(p2 + (uint32_t)p3);
    if (idx <= 0xa) {
        CALL_CDECL(0x56a490, p1, idx);
        addr = 0xa55d74 + (uint32_t)idx * 0x90 + (p1 & 1) * 0xd44;
        CALL_CDECL(0x5bddf0, addr, 0x90);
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
    CALL_CDECL(0x5bddf0, addr, 0x90);
}
