#include "../types/duel_list.h"

GAME_FN(0x43ab10, THISCALL, int32_t, DuelList_GetCount, (DuelList *self)) {
    int32_t kind = self->kind;
    if (kind >= LIST_DECLARE_FIRST && kind <= LIST_DECLARE_LAST) {
        if (!self->cards.first) return 0;
        return (int32_t)(self->cards.last - self->cards.first) >> 2;
    }
    return (int32_t)CALL_THIS(AT_Selection_GetCount, self);
}
