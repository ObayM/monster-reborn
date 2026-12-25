#include "../decomp.h"

/* takes a chosen material off the list of what's still needed */
GAME_FN(0x5920d0, CDECLCALL, void, Fusion_CrossOff, (uint32_t param)) {
    uint16_t *needed = (uint16_t *)ADDR(Fusion_Needed);
    if ((Discard_Left >> 24) & 3) {
        for (int32_t i = 0; i < ((Discard_Left >> 24) & 3); ++i) {
            uint16_t card = needed[i];
            if (card == 0) continue;
            uint32_t kind = (uint16_t)CALL(Card_Kind, card);
            uint32_t param_kind = (uint16_t)CALL(Card_Kind, param);
            if (kind >= 0x7d0) kind -= 0x7d0;
            if (param_kind >= 0x7d0) param_kind -= 0x7d0;
            if (kind == param_kind) {
                needed[i] = 0;
                return;
            }
        }
    }
    if (CALL(Card_IsFusionSubstitute, param & 0xffff) == 0) return;
    if (((Discard_Left >> 24) & 3) == 0) return;
    for (int32_t i = 0; i < ((Discard_Left >> 24) & 3); ++i) {
        uint16_t card = needed[i];
        if (card != 0 && CALL(Card_IsFusionSubstitute, card) != 0) {
            needed[i] = 0;
            return;
        }
    }
}
