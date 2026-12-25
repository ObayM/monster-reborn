#include "../decomp.h"

GAME_FN(0x592040, CDECLCALL, uint32_t, Fusion_StillNeeds, (uint32_t param)) {
    uint16_t *entries = &GAME_VAR(uint16_t, Fusion_Needed);
    uint32_t count = (GAME_VAR(uint32_t, Discard_Left) >> 24) & 3;
    int i = 0;

    if (count == 0) {
        return 0;
    }

    while (i < (int)((GAME_VAR(uint32_t, Discard_Left) >> 24) & 3)) {
        uint16_t entry = entries[i];
        if (entry != 0) {
            uint32_t a = CALL(Card_Kind, (uint32_t)entry) & 0xffff;
            uint32_t b = CALL(Card_Kind, param) & 0xffff;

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
