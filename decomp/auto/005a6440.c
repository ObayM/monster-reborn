#include "../decomp.h"

/* Probes a slot and, on success, applies its value and advances the scanner index. */
GAME_FN(0x5a6440, CDECLCALL, uint32_t, sub_5a6440, (uint32_t param_1)) {
    uint32_t g, side_off, slot, val, cx;

    g = GAME_VAR(uint32_t, 0xa57800);
    if ((g & 0x7f00u) <= 0x400u) {
        side_off = (param_1 & 1u) * 0xd44u;
        do {
            slot = (g >> 8) & 0x7fu;
            val = GAME_VAR(uint32_t, 0xa55d74u + slot * 0x90u + side_off) & 0xfffu;

            if (CALL_CDECL(0x569790, param_1, slot, 0x5a1u) != 0) {
                CALL_CDECL(0x578390, param_1, val, slot);
                CALL_CDECL(0x5787f0, param_1, 800u);

                g = GAME_VAR(uint32_t, 0xa57800);
                cx = ((((g & 0xff00u) + 0x100u) ^ g) & 0x7f00u);
                GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)cx;
                return 0;
            }

            g = GAME_VAR(uint32_t, 0xa57800);
            cx = ((((g & 0xff00u) + 0x100u) ^ g) & 0x7f00u);
            GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)cx;

            g = GAME_VAR(uint32_t, 0xa57800);
        } while ((g & 0x7f00u) <= 0x400u);
    }

    return 1;
}
