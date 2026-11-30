#include "../decomp.h"

/* shuffles/reorders a player's dword table (index = param & 1) depending on a game-state value */
GAME_FN(0x568d80, CDECLCALL, void, sub_568d80_568d80, (uint32_t param_1, int32_t param_2)) {
    uint32_t idx = param_1 & 1;
    uint32_t pbase = 0xa55d68 + idx * 0xd44;
    uint32_t tbase = 0xa56574 + idx * 0x351 * 4;

    if (GAME_VAR(uint8_t, pbase + 1) == 0)
        return;

    if ((int32_t)CALL_CDECL(0x44baa0) <= 0x3e8) {
        int32_t cnt = (int32_t)((uint32_t)(GAME_VAR(uint16_t, pbase) >> 8) * (uint32_t)param_2);
        while (cnt > 0) {
            uint32_t a = CALL_CDECL(0x5bddb0, (uint32_t)(GAME_VAR(uint16_t, pbase) >> 8));
            uint32_t b = CALL_CDECL(0x5bddb0, (uint32_t)(GAME_VAR(uint16_t, pbase) >> 8));
            CALL_CDECL(0x5675d0, tbase + a * 4, tbase + b * 4);
            cnt--;
        }
        if (((((GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3) >> (param_1 & 31)) & 1) != 0) {
            CALL_CDECL(0x568ed0, 1, 0x10, 0x14);
            CALL_CDECL(0x568ed0, 1, 0x11, 0x14);
            CALL_CDECL(0x568ed0, 1, 0x12, 0x14);
            CALL_CDECL(0x568ed0, 1, 0x13, 0x14);
            CALL_CDECL(0x568ed0, 1, 0x14, 0x14);
        }
    } else {
        uint32_t n = (uint32_t)(GAME_VAR(uint16_t, pbase) >> 8);
        if ((int32_t)(n - 1) < 0)
            return;
        uint32_t ptr = tbase + (n - 1) * 4;
        uint32_t k = n;
        uint32_t cnt = n;
        do {
            uint32_t r = CALL_CDECL(0x5bddb0, k);
            CALL_CDECL(0x5675d0, ptr, tbase + r * 4);
            ptr -= 4;
            k--;
            cnt--;
        } while (cnt != 0);
    }
}
