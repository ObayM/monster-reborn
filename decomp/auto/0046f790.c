#include "../decomp.h"

/* forwards this and one argument to CardInfo_Draw */
GAME_FN(0x46f790, THISCALL, uint32_t, DeckCardInfo_DrawText, (uint32_t self, uint32_t p)) {
    return CALL(CardInfo_Draw, self, p);
}
