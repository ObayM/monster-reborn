#include "../types/duel_list.h"

/* marks the five card slots active and moves the pointer to the selected one */
GAME_FN(0x43ac20, THISCALL, uint32_t, DuelList_ShowSlots, (DuelList *self)) {
    for (int i = 0; i < 5; i++) {
        Popup *slot = (Popup *)self->slots[i].obj;
        if (slot != NULL)
            slot->active = 1;
    }
    return CALL(DuelList_PointAtSlot, self, self->selected_slot);
}
