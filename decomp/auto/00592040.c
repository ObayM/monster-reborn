#include "../decomp.h"

/* returns 1 if param's card id (mod 2000) matches a nonzero entry in the card id list */
GAME_FN(0x592040, CDECLCALL, uint32_t, CardIdMatchesList_592040, (uint32_t param)) {
    uint16_t *entries = &GAME_VAR(uint16_t, 0xa55d40);
    uint32_t count = (GAME_VAR(uint32_t, 0xa55d3c) >> 24) & 3;
    int i = 0;

    if (count == 0) {
        return 0;
    }

    while (i < (int)((GAME_VAR(uint32_t, 0xa55d3c) >> 24) & 3)) {
        uint16_t entry = entries[i];
        if (entry != 0) {
            uint32_t a = CALL_CDECL(0x4022e0, (uint32_t)entry) & 0xffff;
            uint32_t b = CALL_CDECL(0x4022e0, param) & 0xffff;

            if ((int32_t)b >= 2000) {
                b -= 2000;
            }
            if ((int32_t)a >= 2000) {
                a -= 2000;
            }
            if (a == b) {
                return 1;
            }
        }
        i++;
    }
    return 0;
}
