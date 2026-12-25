#include "../decomp.h"

/* takes a chosen material off the list of what's still needed */
GAME_FN(0x5920d0, CDECLCALL, void, Fusion_CrossOff, (uint32_t param)) {
    uint32_t count = (GAME_VAR(uint32_t, Discard_Left) >> 24) & 3;
    int32_t i = 0;
    uint16_t *slot = (uint16_t *)Fusion_Needed;
    if ((int8_t)count > 0) {
        do {
            uint16_t v = *slot;
            if (v != 0) {
                uint32_t u = CALL(Card_Kind, (uint32_t)v) & 0xffff;
                uint32_t b = CALL(Card_Kind, param) & 0xffff;
                if (b >= 0x7d0) b -= 0x7d0;
                if (u >= 0x7d0) u -= 0x7d0;
                if (u == b) {
                    ((uint16_t *)0xa55d40)[i] = 0;
                    return;
                }
            }
            count = (GAME_VAR(uint32_t, Discard_Left) >> 24) & 3;
            i++;
            slot++;
        } while (i < (int32_t)count);
    }
    if (CALL(Card_IsFusionSubstitute, param & 0xffff) == 0) return;
    count = (GAME_VAR(uint32_t, Discard_Left) >> 24) & 3;
    if ((int8_t)count <= 0) return;
    int32_t j = 0;
    uint16_t *slot2 = (uint16_t *)Fusion_Needed;
    do {
        uint16_t v = *slot2;
        if (v != 0 && CALL(Card_IsFusionSubstitute, (uint32_t)v) != 0) {
            ((uint16_t *)0xa55d40)[j] = 0;
            return;
        }
        count = (GAME_VAR(uint32_t, Discard_Left) >> 24) & 3;
        j++;
        slot2++;
    } while (j < (int32_t)count);
}
