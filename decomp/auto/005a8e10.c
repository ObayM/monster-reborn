#include "../decomp.h"

/* scans the current side's list for a usable entry, then acts on the entry at the selected index */
GAME_FN(0x5a8e10, CDECLCALL, uint32_t, sub_5a8e10, (uint32_t flags)) {
    uint32_t side = GAME_VAR(uint32_t, 0xa54e5c) & 1;
    uint32_t f2 = flags & 2;
    uint32_t f4 = flags & 4;
    uint32_t f10 = flags & 0x10;
    uint32_t f8 = flags & 8;
    uint32_t f1 = flags & 1;
    uint32_t base = side * 0x351;

    if (GAME_VAR(uint8_t, 0xa55d68 + base * 4) == 0)
        return 1;

    int32_t i = 0;
    uint32_t p = 0xa56434 + base * 4;
    if ((uint16_t)GAME_VAR(uint8_t, 0xa55d68 + base * 4) == 0)
        return 1;
    do {
        uint32_t v = GAME_VAR(uint16_t, p) & 0xfff;
        if (v != 0
            && (f1 == 0 || CALL_CDECL(0x402690, v) != 0)
            && (f8 == 0 || (uint16_t)CALL_CDECL(0x4025d0, v) == 0x16)
            && (f4 == 0 || (uint16_t)CALL_CDECL(0x4025d0, v) != 0x16)
            && CALL_CDECL(0x570be0, side, p) == 0) {
            if (CALL_CDECL(0x5aa440, 1) == 0)
                return 0;
            int ok = 1;
            uint32_t idx = GAME_VAR(uint32_t, 0xa5504c);
            uint32_t addr = 0xa56434 + (idx + base) * 4;
            uint32_t w = GAME_VAR(uint16_t, addr) & 0xfff;
            if (f1 != 0 && CALL_CDECL(0x402690, w) == 0)
                ok = 0;
            if (f8 != 0 && (uint16_t)CALL_CDECL(0x4025d0, w) != 0x16)
                ok = 0;
            if (f4 != 0 && (uint16_t)CALL_CDECL(0x4025d0, w) == 0x16)
                ok = 0;
            if (CALL_CDECL(0x570be0, side, addr) == 0 && ok && CALL_CDECL(0x5aa480) != 0) {
                if (f10 != 0) {
                    CALL_CDECL(0x575a10, side, GAME_VAR(uint32_t, 0xa5504c));
                    return 1;
                }
                CALL_CDECL(0x575970, side, GAME_VAR(uint32_t, 0xa5504c), f2);
                return 1;
            }
            return 0;
        }
        p += 4;
        i++;
    } while (i < (int32_t)(uint32_t)GAME_VAR(uint8_t, 0xa55d68 + base * 4));
    return 1;
}
