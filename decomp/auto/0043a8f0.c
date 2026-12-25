#include "../types/duel_list.h"

/* Stores the picked card as the answer. */
GAME_FN(0x43a8f0, THISCALL, uint32_t, DuelList_Choose, (DuelList *self, int32_t slot)) {
    int32_t kind = self->kind;
    if (kind < LIST_DECLARE_FIRST) {
        self->popup.done = 1;
        self->popup.answer = slot;
        return (uint32_t)slot;
    }
    if (kind <= LIST_DECLARE_LAST) {
        uint32_t card = ((uint32_t *)self->cards.first)[slot];
        self->popup.done = 1;
        self->popup.answer = card;
        return card;
    }
    self->popup.done = 1;
    self->popup.answer = slot;
    return (uint32_t)kind;
}
