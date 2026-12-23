#include "../decomp.h"

/* advances a small tri-state machine and posts an event on the initial transition */
GAME_FN(0x5a40f0, CDECLCALL, uint32_t, sub_5a40f0_5a40f0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t state = (GAME_VAR(uint32_t, 0xa57810) & 0xffff) >> 9;

    if (state == 0) {
        uint8_t lo = GAME_VAR(uint8_t, 0xa577fa);
        uint32_t v = GAME_VAR(uint32_t, 0xa577fc);

        GAME_VAR(uint16_t, 0xa577fa) = (uint16_t)((uint16_t)lo | 0x0600);
        GAME_VAR(uint16_t, 0xa577fc) = (uint16_t)((v & 0xff01) | 0x1);

        CALL_CDECL(0x5798f0, 0, 1);

        if (param_2 != 0) {
            uint32_t edx = GAME_VAR(uint32_t, 0xa57840);
            uint32_t ecx = GAME_VAR(uint8_t, 0xa57841) & 7;
            edx = (edx << 15) | 0x35;
            CALL_CDECL(0x5b9170, edx, ecx, 1, 0);
        }

        {
            uint32_t g = GAME_VAR(uint32_t, 0xa57810);
            GAME_VAR(uint8_t, 0xa57840) |= 0x40;
            GAME_VAR(uint16_t, 0xa57810) =
                (uint16_t)(((g & 0xfe00) + 0x200) ^ (g & 0x1ff));
        }
        return 0;
    } else if (state == 1) {
        CALL_CDECL(0x5a4090, param_1);
        return ((GAME_VAR(uint16_t, 0xa577fa) & 0xff00) == 0x900) ? 1 : 0;
    }

    return 0;
}
