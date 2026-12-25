#include "../decomp.h"

/* whether one of the cards still needed for a fusion is this card */
GAME_FN(0x592040, CDECLCALL, uint32_t, Fusion_StillNeeds, (uint32_t card))
{
    uint16_t *needed = &Fusion_Needed;
    uint32_t count = (Discard_Left >> 24) & 3;

    if (count == 0) return 0;

    for (int i = 0; i < (int)((Discard_Left >> 24) & 3); ++i) {
        uint16_t entry = needed[i];
        if (entry != 0) {
            uint32_t a = CALL(Card_Kind, (uint32_t)entry) & 0xffff;
            uint32_t b = CALL(Card_Kind, card) & 0xffff;

            if ((int32_t)b >= 2000) b -= 2000;
            if ((int32_t)a >= 2000) a -= 2000;
            if (a == b) return 1;
        }
    }
    return 0;
}
