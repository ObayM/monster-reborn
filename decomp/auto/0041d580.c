#include "../types/card_view.h"

/* Finds the card view for a spot word, tells it where to move, and lets go of the temporary reference to it. */
GAME_FN(0x41d580, THISCALL, uint32_t, CardViews_MoveInPlace, (CardViews *self, uint16_t *src)) {
    SharedRef local;
    void *view = NULL;

    local.obj = NULL;
    local.vtbl = ADDR(CardViewRef_Vtable);
    local.prev = NULL;
    local.next = NULL;

    CardSpot spot;
    spot.word = *src;

    if (spot.place != 0x0b) {
        uint32_t entry;
        if (spot.place < 10) entry = spot.index + spot.place;
        else entry = spot.place;

        SharedRef *slot = &self->side[spot.player].table[entry];

        if (slot != &local) {
            CALL_THIS(GAME_VAR(uint32_t, ADDR(CardViewRef_Vtable) + 0x4), &local);
            if (slot->next != NULL) {
                SharedRef *prev = slot->prev;
                local.next = slot;
                local.prev = prev;
                prev->next = &local;
                slot->prev = &local;
            }
            view = slot->obj;
            local.obj = view;
        }
    }

    CALL(CardView_MoveTo, view, src);
    local.vtbl = ADDR(CardViewRef_Vtable);

    SharedRef *next = local.next;
    if (next == NULL) return 0;
    if (next == &local) {
        void *obj = local.obj;
        if (obj == NULL) return (uint32_t)(uintptr_t)&local;
        return VCALL(obj, CARDVIEW_DELETE, 1);
    }
    next->prev = local.prev;
    /* both are read again, the store above may have moved them */
    SharedRef *prev = *(SharedRef *volatile *)&local.prev;
    prev->next = *(SharedRef *volatile *)&local.next;
    return (uint32_t)(uintptr_t)prev;
}
