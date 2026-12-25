#include "../types/card_view.h"

/* Stores the card's id and, for a real card, copies its attack and defense. */
GAME_FN(0x418b10, THISCALL, void, CardView_SetCardId, (CardView *self, int32_t id)) {
    self->card = id;
    CALL(CardArt_SetCard, &self->art, id);
    if (id > 0) {
        self->attack = CALL(Card_Attack, id) & 0xffff;
        self->defense = CALL(Card_Defense, id) & 0xffff;
    }
}
