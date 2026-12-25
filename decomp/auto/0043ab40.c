#include "../types/duel_list.h"

/* a card of a list to declare, otherwise one of the picked cards */
GAME_FN(0x43ab40, THISCALL, uint32_t, DuelList_GetCard, (DuelList *self, uint32_t index)) {
    int32_t kind = self->kind;
    if (kind >= LIST_DECLARE_FIRST && kind <= LIST_DECLARE_LAST) {
        return ((uint32_t *)self->cards.first)[index];
    }
    return CALL(Selection_GetCardValidated, index);
}
