#include "../decomp.h"

/* Tries the slot selected by the packed global selector and rotates the selector afterward. */
GAME_FN(0x5a6870, CDECLCALL, uint32_t, sub_5a6870, (uint32_t param_1))
{
    uint32_t g = GAME_VAR(uint32_t, 0xa57800);

    if ((g & 0x7f00) < 0x500) {
        uint32_t side = param_1 & 1;
        uint32_t edi = param_1;

        do {
            uint32_t esi = ((g >> 8) & 0x7f) + 5;
            uint32_t ebx = (&GAME_VAR(uint32_t, 0xa55d74))[esi * 0x24 + side * 0x351] & 0xfff;

            if (CALL_CDECL(0x569790, edi, esi, 0x589) != 0) {
                edi = CALL_CDECL(0x56fb40, edi, esi) & 0xffff;

                if (edi != 0xffff) {
                    CALL_CDECL(0x578390, param_1, ebx, esi);
                    CALL_CDECL(0x5784e0, edi & 0xff, 500);

                    g = GAME_VAR(uint32_t, 0xa57800);
                    {
                        uint32_t toggle = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
                        GAME_VAR(uint32_t, 0xa57800) = g ^ toggle;
                    }
                    return 0;
                }

                edi = param_1;
            }

            g = GAME_VAR(uint32_t, 0xa57800);
            {
                uint32_t toggle = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
                GAME_VAR(uint32_t, 0xa57800) = g ^ toggle;
            }
            g = GAME_VAR(uint32_t, 0xa57800);
        } while ((g & 0x7f00) < 0x500);
    }

    return 1;
}
