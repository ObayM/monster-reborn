#include "../decomp.h"

GAME_FN(0x5691d0, CDECLCALL, void, Deck_DrawToHand, (uint32_t fmt)) {
    uint32_t saved = fmt;
    if (CALL(Deck_TakeAt, saved, 0, &fmt) != 0) {
        CALL(Hand_AddCard, saved, &fmt);
    }
}
