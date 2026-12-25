#include "../types/deck_table.h"

/* adds amount to the count of the entry with the given card in that row's shown list, creating the entry if missing;
 * returns the new count, or 0 when the trunk already lists the card */
GAME_FN(0x464c80, THISCALL, uint32_t, DeckTable_AddToList, (DeckTable *self, int32_t type, int32_t card, int32_t amount)) {
    Vector *list = &self->shown[type];
    SharedRef *entries;
    int32_t count;

    if (type == DECK_ROW_TRUNK) {
        Vector *trunk = &self->all[DECK_ROW_TRUNK];
        int32_t i = 0;
        for (;;) {
            entries = (SharedRef *)trunk->first;
            count = entries ? (int32_t)((uint8_t *)trunk->last - (uint8_t *)entries) >> 4 : 0;
            if (i >= count) break;
            CardEntry *entry = entries[i].obj;
            if (entry->card == card) {
                entry->count = entry->count + amount;
                return 0;
            }
            i++;
        }
    }

    int32_t i = 0;
    for (;;) {
        entries = (SharedRef *)list->first;
        count = entries ? (int32_t)((uint8_t *)list->last - (uint8_t *)entries) >> 4 : 0;
        if (i >= count) break;
        if (((CardEntry *)entries[i].obj)->card == card) break;
        i++;
    }

    entries = (SharedRef *)list->first;
    count = entries ? (int32_t)((uint8_t *)list->last - (uint8_t *)entries) >> 4 : 0;

    if (i == count) {
        CardEntry *entry = (CardEntry *)CALL(Mem_Alloc, 0xc);
        if (entry != NULL) {
            entry->count = 1;
            entry->card = card;
            entry->first = -1;
        }
        SharedRef ref;
        ref.obj = NULL;
        ref.vtbl = ADDR(ArrayRef_Vtable);
        ref.prev = NULL;
        ref.next = NULL;
        CALL(SharedRef_Set, &ref, entry);
        CALL(Vector_InsertArrayRef, list, list->last, &ref);
        CALL(SharedRef_DestructArray, &ref);
    } else {
        CardEntry *entry = entries[i].obj;
        entry->count = entry->count + amount;
    }
    entries = (SharedRef *)list->first;
    return ((CardEntry *)entries[i].obj)->count;
}
