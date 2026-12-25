#include "../types/card_info.h"

/* stores the asked-for card into the info panel */
GAME_FN(0x41b050, THISCALL, void, CardInfo_SetCard, (CardInfo *self, uint32_t card)) {
    self->card = card;
}
