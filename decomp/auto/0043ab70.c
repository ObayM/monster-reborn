#include "../types/duel_list.h"

/* the lists to declare show no marks */
GAME_FN(0x43ab70, THISCALL, uint32_t, DuelList_GetMark, (DuelList *self, uint32_t index)) {
    int32_t kind = self->kind;
    if (kind >= LIST_DECLARE_FIRST && kind <= LIST_DECLARE_LAST) return 0;
    return CALL(Selection_BuildEntryFlags, index);
}
