#include "../decomp.h"

/* scans slot table entries for a side (1-param_1), advancing bits 8..14 of global 0xa57800 each
   failed probe; on a hit calls 0x578390/0x5784e0, bumps the global again and returns 0, else 1 */
GAME_FN(0x5a6cc0, CDECLCALL, uint32_t, sub_5a6cc0, (uint32_t param_1)) {
    uint32_t eax = GAME_VAR(uint32_t, 0xa57800);
    uint32_t ebx, ebp;

    if ((eax & 0x7f00) >= 0x500) return 1;

    ebx = 1 - param_1;
    ebp = (ebx & 1) * 3396u; /* 0x351 * 4 */

    for (;;) {
        uint32_t esi = ((eax >> 8) & 0x7f) + 5;
        uint32_t edi = GAME_VAR(uint32_t, 0xa55d74 + esi * 144u + ebp) & 0xfff;

        if (CALL_CDECL(0x569790, ebx, esi, 0x516) != 0) {
            CALL_CDECL(0x578390, ebx, edi, esi);
            CALL_CDECL(0x5784e0, 1 - ebx, 0x1f4);
            eax = GAME_VAR(uint32_t, 0xa57800);
            {
                uint32_t ecx = ((((eax & 0xff00) + 0x100) ^ eax) & 0x7f00);
                GAME_VAR(uint16_t, 0xa57800) =
                    (uint16_t)(GAME_VAR(uint16_t, 0xa57800) ^ (uint16_t)ecx);
            }
            return 0;
        }

        eax = GAME_VAR(uint32_t, 0xa57800);
        {
            uint32_t ecx = ((((eax & 0xff00) + 0x100) ^ eax) & 0x7f00);
            GAME_VAR(uint16_t, 0xa57800) =
                (uint16_t)(GAME_VAR(uint16_t, 0xa57800) ^ (uint16_t)ecx);
        }
        eax = GAME_VAR(uint32_t, 0xa57800);
        if ((eax & 0x7f00) >= 0x500) return 1;
    }
}
