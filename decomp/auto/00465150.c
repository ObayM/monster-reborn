#include "../types/deck_table.h"

/* how many entries one of the shown lists holds, counted the way the original counts it */
static int32_t Shown_Count(Vector *list) {
    uint32_t diff;
    if (!list->first)
        return 0;
    diff = (uint32_t)list->last - (uint32_t)list->first;
    if ((int32_t)diff < 0)
        return (int32_t)~((~diff) >> 4); /* the same as an arithmetic shift right by 4 */
    return (int32_t)(diff >> 4);
}

/* take the given number of copies of the given card out of one of the shown lists,
   removing the entry entirely when it runs out */
GAME_FN(0x465150, THISCALL, uint32_t, DeckTable_TakeFromList, (DeckTable *self, int32_t slot, uint32_t key, int32_t amount)) {
    Vector *list = &self->shown[slot];
    int32_t idx = 0;
    uint32_t offset = 0;
    int32_t count;

    for (;;) {
        SharedRef *ref;
        count = Shown_Count(list);
        if (idx >= count)
            break;
        ref = (SharedRef *)((uint8_t *)list->first + offset);
        if (((CardEntry *)ref->obj)->card == key)
            break;
        idx++;
        offset += 0x10u;
    }
    count = Shown_Count(list);
    if (idx == count)
        return 0;

    if (slot == DECK_ROW_TRUNK) {
        SharedRef *ref = (SharedRef *)((uint8_t *)list->first + (uint32_t)idx * 0x10u);
        CardEntry *entry = (CardEntry *)ref->obj;
        int32_t left = entry->count;
        if (left >= amount)
            entry->count = left - amount;
        ref = (SharedRef *)((uint8_t *)list->first + (uint32_t)idx * 0x10u);
        return (uint32_t)((CardEntry *)ref->obj)->count;
    }

    {
        SharedRef *ref = (SharedRef *)((uint8_t *)list->first + (uint32_t)idx * 0x10u);
        CardEntry *entry = (CardEntry *)ref->obj;
        int32_t left = entry->count;
        if (left > amount) {
            entry->count = left - amount;
            ref = (SharedRef *)((uint8_t *)list->first + (uint32_t)idx * 0x10u);
            return (uint32_t)((CardEntry *)ref->obj)->count;
        }
        {
            /* the entry goes away: move the ones after it down, then let the last one go */
            SharedRef *src = ref + 1;
            SharedRef *last = (SharedRef *)list->last;
            if (src != last) {
                SharedRef *dst = src - 1;
                do {
                    CALL(SharedRef_Assign, dst, src);
                    src++;
                    dst++;
                } while (src != last);
            }
            last = (SharedRef *)list->last;
            {
                SharedRef *spare = last - 1;
                if (spare != last) {
                    do {
                        CALL_THIS(FIELD(uint32_t, spare->vtbl, 0), spare, 0);
                        spare++;
                    } while (spare != last);
                }
            }
            list->last = (uint8_t *)((SharedRef *)list->last - 1);
            return 0;
        }
    }
}
