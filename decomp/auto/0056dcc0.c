#include "../decomp.h"

/* counts how many of the 5 active slots for the selected group pass the check routine */
GAME_FN(0x56dcc0, CDECLCALL, uint32_t, sub_56dcc0_56dcc0, (uint32_t param_1, uint32_t param_2)) {
    int i;
    uint32_t count = 0;
    uint8_t *p = (uint8_t *)(0x00a55d7a + (param_1 & 1) * 0xd44);

    for (i = 0; i < 5; i++) {
        if ((*(uint32_t *)(p - 6) & 0xfff) != 0 && (p[0] & 2) != 0) {
            if (CALL_CDECL(0x56d740, param_1, (uint32_t)i, param_2) != 0) {
                count++;
            }
        }
        p += 0x90;
    }
    return count;
}
