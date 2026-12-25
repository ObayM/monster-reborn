#include "../types/deck_card_info.h"
#include "../pictures.h"

GAME_FN(0x46f330, THISCALL, uint32_t, DeckCardInfo_DrawFrameRow, (DeckCardInfo *self, uint32_t target, uint32_t flags)) {
    int index = 1;
    uint32_t pic = picture(&self->pictures, &index);
    return CALL_THIS(VIRTUAL(target, 0xc), target, pic, 0xb, flags, 0, 0, 0);
}
