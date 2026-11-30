#include "../decomp.h"

/* sums FUN_0056a0d0 over occupied slots of both sides, skipping the slot matching param_2; returns 0 if FUN_005699c0(0x58a) > 0 */
GAME_FN(0x56a200, CDECLCALL, int32_t, sub_56a200_56a200, (uint32_t param_1, uint32_t param_2)) {
    int32_t total = 0;
    int32_t r = (int32_t)CALL_CDECL(0x5699c0, 0x58a);
    if (0 < r) {
        return 0;
    }
    for (uint32_t side = 0; (int32_t)side < 2; side++) {
        uint32_t base = 0xa55d74 + (side & 1) * 0x351 * 4;
        for (int32_t slot = 0; slot < 5; slot++) {
            uint32_t addr = base + (uint32_t)slot * 0x90;
            if ((GAME_VAR(uint32_t, addr) & 0xfff) != 0) {
                uint32_t key = (((uint32_t)slot & 0xff) << 8) | (side & 0xff);
                if (key != param_2) {
                    total += (int32_t)CALL_CDECL(0x56a0d0, param_1, side, (uint32_t)slot);
                }
            }
        }
    }
    return total;
}
