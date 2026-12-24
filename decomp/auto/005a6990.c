#include "../decomp.h"

/* scans slots for the given side, applies the slot effect on success and advances a rotating global index */
GAME_FN(0x5a6990, CDECLCALL, uint32_t, sub_5a6990, (uint32_t param_1)) {
    uint32_t g = GAME_VAR(uint32_t, 0xa57800);
    if ((g & 0x7f00) >= 0x500)
        return 1;
    for (;;) {
        uint32_t slot = ((g >> 8) & 0x7f) + 5;
        uint32_t side = param_1 & 1;
        uint32_t val = *(uint32_t *)(0xa55d74 + slot * 0x90 + side * 0xD44) & 0xfff;
        if (CALL_CDECL(0x569790, param_1, slot, 0x58b) != 0) {
            uint32_t u = CALL_CDECL(0x56fb40, param_1, slot) & 0xffff;
            if (u != 0xffff) {
                CALL_CDECL(0x578390, param_1, val, slot);
                CALL_CDECL(0x5784e0, u & 0xff, 0x1f4);
                uint32_t gp = GAME_VAR(uint32_t, 0xa57800);
                uint32_t m = (((gp & 0xff00) + 0x100) ^ gp) & 0x7f00;
                GAME_VAR(uint32_t, 0xa57800) = gp ^ m;
                return 0;
            }
        }
        uint32_t gp = GAME_VAR(uint32_t, 0xa57800);
        uint32_t m = (((gp & 0xff00) + 0x100) ^ gp) & 0x7f00;
        GAME_VAR(uint32_t, 0xa57800) = gp ^ m;
        g = GAME_VAR(uint32_t, 0xa57800);
        if ((g & 0x7f00) >= 0x500)
            return 1;
    }
}
