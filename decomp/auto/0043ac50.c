#include "../types/duel_list.h"

GAME_FN(0x43ac50, THISCALL, void, DuelList_HideSlots, (DuelList *self)) {
    for (int i = 0; i < 5; i++) {
        Popup *slot = (Popup *)self->slots[i].obj;
        if (slot != NULL)
            slot->active = 0;
    }
}
