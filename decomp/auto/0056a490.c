#include "../decomp.h"

/* scans 2 boards x 12 rows and removes entries matching the two-byte value for selected entry types */
GAME_FN(0x56a490, CDECLCALL, uint32_t, Board_RemoveMatching_56a490, (uint32_t param_1, uint32_t param_2)) {
    uint16_t match = (uint16_t)((param_1 & 0xff) | ((param_2 & 0xff) << 8));
    int b, r, i;

    for (b = 0; b < 2; b++) {
        uint8_t *board = (uint8_t *)(0x00a55d7e + (uint32_t)b * 0xd44u);
        for (r = 0; r < 12; r++) {
            uint8_t *row = board + (uint32_t)r * 0x90u;
            i = 0;
            while (i < (int)FIELD(uint16_t, row, 0x00)) {
                uint8_t type = (uint8_t)(FIELD(uint8_t, row, 0x42 + i * 2) & 0x0f);
                if (type >= 1 && type <= 8 && type != 3) {
                    if (FIELD(uint16_t, row, 0x02 + i * 2) == match) {
                        CALL_CDECL(0x5695e0, (uint32_t)b, (uint32_t)r, (uint32_t)i);
                        i--;
                    }
                }
                i++;
            }
        }
    }
    return 2;
}
