#include "../decomp.h"

/* dispatches on the low byte of the mode word at 0xa55c8e: 0/1 -> check, 2 -> bit update, else -> selector-based notify */
GAME_FN(0x5971a0, CDECLCALL, uint32_t, sub_5971a0, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t state = (uint32_t)GAME_VAR(uint8_t, 0xa55c8e);
    if (state <= 1) {
        if (CALL_CDECL(0x593a20, (uint32_t)param_1, param_2) == 0)
            return 0;
    } else if (state == 2) {
        uint32_t r = CALL_CDECL(0x583440, (uint32_t)param_1, 0);
        uint32_t sel = CALL_CDECL(0x56f9e0, r & 0xff, (r >> 8) & 0xff);
        uint32_t sh = (((sel & 0xff) - 1u) & 31u);
        uint32_t mask = (1u << sh) ^ 0xffu;
        uint32_t bit = (uint32_t)(param_1[2] & 1);
        CALL_CDECL(0x5bcf80, bit, 1, mask);
    } else {
        uint32_t v = (uint32_t)GAME_VAR(uint16_t, 0xa57822);
        uint32_t idx = 1;
        if ((v & 1) == 0) {
            uint32_t ecx = 0;
            do {
                idx++;
                ecx++;
            } while ((v & (1u << (ecx & 31))) == 0);
        }
        CALL_CDECL(0x592a50, (uint32_t)param_1, idx);
        return 1;
    }
    {
        uint8_t al = GAME_VAR(uint8_t, 0xa55c8e);
        uint8_t cl = (uint8_t)((uint8_t)(al + 1) ^ al);
        GAME_VAR(uint16_t, 0xa55c8e) ^= (uint16_t)cl;
    }
    return 0;
}
