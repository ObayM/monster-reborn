#include "../decomp.h"

/* runs a chain of setup steps and per-player/slot init; returns 1 on any failure, 0 otherwise */
GAME_FN(0x5ba060, CDECLCALL, uint32_t, sub_5ba060, (void)) {
    uint32_t s, i, p, slot;
    uint8_t a = GAME_VAR(uint8_t, 0xa577fa);

    if ((a & 0x10) && (((GAME_VAR(uint8_t, 0xa54e5c) ^ a) & 1) != 0)) {
        return 0;
    }
    if (CALL_CDECL(0x598d70)) return 1;
    CALL_CDECL(0x59ca20, 0xffffffff);
    if (CALL_CDECL(0x59cbb0)) return 1;
    if (CALL_CDECL(0x59d5f0)) return 1;
    if (CALL_CDECL(0x59cf30)) return 1;
    if (CALL_CDECL(0x59d790)) return 1;
    if (CALL_CDECL(0x59dab0)) return 1;
    if (CALL_CDECL(0x59d8f0)) return 1;
    if (CALL_CDECL(0x59cd70)) return 1;
    if ((GAME_VAR(uint8_t, 0xa577ec) & 1) == 0) {
        if (CALL_CDECL(0x59d090)) return 1;
    }

    for (i = 0; (int32_t)i < 2; i++) {
        s = (GAME_VAR(uint8_t, 0xa577fa) & 1) ^ i;
        if (CALL_CDECL(0x56d3f0, s)) {
            CALL_CDECL(0x579930, s, 3, 1);
            CALL_CDECL(0x579930, s, 4, 1);
        } else {
            CALL_CDECL(0x579930, s, 3, 0);
            if (GAME_VAR(uint8_t, 0xa56430 + (s & 1) * 0xd44) & 0x10) {
                CALL_CDECL(0x5797e0, s);
            }
        }
    }

    for (p = 0; (int32_t)p < 2; p++) {
        uint32_t pl = (GAME_VAR(uint8_t, 0xa577fa) & 1) ^ p;
        uint32_t addr = 0xa55d7a + (pl & 1) * 0xd44;
        for (slot = 0; (int32_t)slot < 5; slot++) {
            if ((GAME_VAR(uint32_t, addr - 6) & 0xfff) != 0) {
                if ((GAME_VAR(uint8_t, addr) & 2) == 0) {
                    CALL_CDECL(0x574b80, pl, slot);
                }
                CALL_CDECL(0x574480, pl, slot);
                if (CALL_CDECL(0x5743f0, pl, slot)) return 1;
            }
            addr += 0x90;
        }
    }
    return 0;
}
