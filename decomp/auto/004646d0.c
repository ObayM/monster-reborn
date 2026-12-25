#include "../types/deck_table.h"

/* calls the destructor of every shared reference between two pointers; the caller empties the range */
static void DestroyRange_4646d0(SharedRef *begin, SharedRef *end) {
    for (SharedRef *ref = begin; ref != end; ref++) {
        uint32_t vtbl = ref->vtbl;
        CALL_THIS(*(uint32_t *)vtbl, ref, 0);
    }
}

/* destroys every card list (rows, all and shown, one group per iteration) and resets the sorts and totals */
static void ClearLists_4646d0(DeckTable *self) {
    Vector *rows = self->rows;
    Vector *all = self->all;
    Vector *shown = self->shown;
    int32_t *unknown_f0 = self->unknown_f0;
    int32_t *sorts = self->sort;

    for (int group = 0; group < 4; group++) {
        SharedRef *begin;

        begin = (SharedRef *)rows[group].first;
        DestroyRange_4646d0(begin, (SharedRef *)rows[group].last);
        rows[group].last = (uint8_t *)begin;

        begin = (SharedRef *)all[group].first;
        DestroyRange_4646d0(begin, (SharedRef *)all[group].last);
        all[group].last = (uint8_t *)begin;

        begin = (SharedRef *)shown[group].first;
        DestroyRange_4646d0(begin, (SharedRef *)shown[group].last);
        shown[group].last = (uint8_t *)begin;

        unknown_f0[group] = -1;
        sorts[group] = 0;
    }

    for (int i = 0; i < 8; i++)
        self->totals[i] = 0;
}

GAME_FN(0x4646d0, THISCALL, void, DeckTable_Clear, (DeckTable *self)) {
    ClearLists_4646d0(self);
}
