#include "../types/asset_list.h"
#include "../types/deck_table.h"

/* Reads one card property, selected by the sort order minus one. */
static uint32_t SortValue(uint32_t field, CardEntry *entry)
{
    switch (field) {
    case 0: return CALL(Card_SortRank, entry->card) & 0xffff;
    case 1: return CALL(Card_Attack, entry->card) & 0xffff;
    case 2: return CALL(Card_Defense, entry->card) & 0xffff;
    case 3: return CALL(Card_Type, entry->card) & 0xffff;
    case 4: return CALL(Card_Attribute, entry->card) & 0xffff;
    case 5: return CALL(Card_Level, entry->card) & 0xffff;
    case 6: return CALL(Card_Frame, entry->card) & 0xffff;
    case 7: return CALL(Card_SpellIcon, entry->card) & 0xffff;
    default: return 0;
    }
}

/* Finds an entry by sort field. which picks what row counts in (0 shown, 1 all, else row is the vector itself),
 * then receives the comparator */
GAME_FN(0x465c40, THISCALL, int32_t, DeckTable_FindEntry,
        (DeckTable *self, uint32_t row, uint32_t sort_order, uint32_t wanted, uint32_t which))
{
    OwnedArray entries, temp;
    uint32_t list_addr;
    Vector *list;
    int32_t count;
    uint32_t allocation, array_ptr, sort_field, value;

    entries.vtbl = ADDR(AutoArray_Vtable);
    entries.data = 0;
    entries.owns = 0;

    list_addr = row;
    if (which == 0) {
        list_addr = (uint32_t)&self->shown[row];
    } else if (which == 1) {
        list_addr = (uint32_t)&self->all[row];
    }
    list = (Vector *)list_addr;

    {
        uint32_t first = FIELD(uint32_t, list, 4);
        if (first == 0) count = 0;
        else count = (int32_t)(FIELD(uint32_t, list, 8) - first) >> 4;
    }

    allocation = CALL(Mem_Alloc, count * sizeof(CardEntry));
    if (allocation == 0) {
        array_ptr = 0;
    } else {
        int32_t last = (int32_t)((uint32_t)count - 1u);
        if (last >= 0) {
            uint32_t remaining = (uint32_t)last + 1u;
            uint32_t slot = allocation;
            do {
                CALL(CardEntry_Construct, slot);
                slot += sizeof(CardEntry);
            } while (--remaining != 0);
        }
        array_ptr = allocation;
    }

    array_ptr = CALL(AutoArray_Construct, &temp, array_ptr);
    CALL(OwnedArray_MoveFrom, &entries, array_ptr);

    temp.vtbl = ADDR(AutoArray_Vtable);
    CALL(AutoArray_Free, &temp);

    {
        int32_t i = 0;
        uint32_t source_offset = 0;
        uint32_t dest_offset = 0;
        for (;;) {
            uint32_t first = FIELD(uint32_t, list, 4);
            if (first == 0) count = 0;
            else count = (int32_t)(FIELD(uint32_t, list, 8) - first) >> 4;
            if (i >= count) break;
            CardEntry *source = *(CardEntry **)(first + source_offset + offsetof(SharedRef, obj));
            CardEntry *dest = (CardEntry *)((uint32_t)entries.data + dest_offset);
            i++;
            source_offset += sizeof(SharedRef);
            dest->card = source->card;
            dest_offset += sizeof(CardEntry);
            dest->count = source->count;
            dest->first = source->first;
        }
    }

    CALL_THIS(AT_Sort_GetComparer, self, sort_order, &which);

    sort_field = sort_order - 1;
    value = SortValue(sort_field, entries.data);
    if (value == wanted) {
        entries.vtbl = ADDR(AutoArray_Vtable);
        CALL(AutoArray_Free, &entries);
        return 0;
    }

    int32_t run_start = 0;
    int32_t pos = 1;
    for (;;) {
        uint32_t first = FIELD(uint32_t, list, 4);
        if (first == 0) count = 0;
        else count = (int32_t)(FIELD(uint32_t, list, 8) - first) >> 4;
        if (pos >= count) break;

        for (;;) {
            uint32_t first2 = FIELD(uint32_t, list, 4);
            if (first2 == 0) count = 0;
            else count = (int32_t)(FIELD(uint32_t, list, 8) - first2) >> 4;
            if (pos >= count) break;
            if (CALL_CDECL(which,
                    (uint32_t)entries.data + run_start * sizeof(CardEntry),
                    (uint32_t)entries.data + pos * sizeof(CardEntry)) != 0)
                break;
            pos++;
        }

        value = SortValue(sort_field, (CardEntry *)((uint32_t)entries.data + pos * sizeof(CardEntry)));
        if (value == wanted) break;
        run_start = pos;
        pos++;
    }

    {
        void *data = entries.data;
        entries.vtbl = ADDR(AutoArray_Vtable);
        if (data != NULL && entries.owns != 0) {
            CALL(Mem_Free, data);
        }
    }
    return pos;
}
