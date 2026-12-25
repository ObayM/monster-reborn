#include "../types/deck_card_info.h"

/* forwards this and one argument to CardInfo_Draw */
GAME_FN(0x46f790, THISCALL, uint32_t, DeckCardInfo_DrawText, (DeckCardInfo *self, uint32_t arg)) {
    return CALL(CardInfo_Draw, self, arg);
}
