/* Sorting and filtering the lists */
#include "../types/asset_list.h"
#include "../types/card_tile.h"
#include "../types/deck_table.h"

/* gives the comparison routine of a sort order (1..8), or leaves *comparer alone for other values */
GAME_FN(0x465340, STDCALL, void, Sort_GetComparer, (uint32_t order, uint32_t *comparer)) {
    switch (order) {
    case 1: *comparer = AT_Compare_CardNumber; break;
    case 2: *comparer = AT_Compare_CardAttackDesc; break;
    case 3: *comparer = AT_Compare_CardDefense; break;
    case 4: *comparer = AT_Compare_CardType; break;
    case 5: *comparer = AT_Compare_CardAttribute; break;
    case 6: *comparer = AT_Compare_CardLevelDesc; break;
    case 7: *comparer = AT_Compare_CardFrame; break;
    case 8: *comparer = AT_Compare_CardSpellIcon; break;
    default: break;
    }
}

/* compare two cards by their sort rank, for sorting a list */
GAME_FN(0x4653e0, CDECLCALL, int32_t, Compare_CardNumber, (uint32_t *a, uint32_t *b)) {
    uint32_t card_a = *a;
    uint16_t rank_b = (uint16_t)CALL(Card_SortRank, *b);
    return (uint16_t)CALL(Card_SortRank, card_a) - rank_b;
}

/* compare two cards by their frame, for sorting */
GAME_FN(0x465410, CDECLCALL, int32_t, Compare_CardFrame, (uint32_t *a, uint32_t *b)) {
    uint32_t x = *a;
    uint16_t y = (uint16_t)CALL(Card_Frame, *b);
    return (int32_t)(uint16_t)CALL(Card_Frame, x) - y;
}

/* descending sort order by attack, highest first */
GAME_FN(0x465440, CDECLCALL, int32_t, Compare_CardAttackDesc, (uint32_t *a, uint32_t *b))
{
    uint32_t x = *a;
    uint16_t y = CALL(Card_Attack, *b);
    return y - (uint16_t)CALL(Card_Attack, x);
}

/* compares two cards by their defense, ascending */
GAME_FN(0x465480, CDECLCALL, uint32_t, Compare_CardDefense, (uint32_t *a, uint32_t *b)) {
    uint32_t card_a = *a;
    uint32_t card_b = *b;
    uint32_t defense_b = CALL(Card_Defense, card_b) & 0xffff;
    uint32_t defense_a = CALL(Card_Defense, card_a) & 0xffff;
    return defense_b - defense_a;
}

/* compares the low 16 bits of Card_Type(*a) against those of Card_Type(*b) */
GAME_FN(0x4654c0, CDECLCALL, uint32_t, Compare_CardType, (uint32_t *a, uint32_t *b))
{
    uint32_t aVal = *a;
    uint32_t bVal = *b;
    uint32_t type_of_b = CALL(Card_Type, bVal) & 0xffff;
    return (CALL(Card_Type, aVal) & 0xffff) - type_of_b;
}

/* sort order of two cards by their attribute */
GAME_FN(0x4654f0, CDECLCALL, int32_t, Compare_CardAttribute, (uint32_t *a, uint32_t *b))
{
    uint32_t card_a = *a;
    uint16_t attribute_b = (uint16_t)CALL(Card_Attribute, *b);
    return (int32_t)(uint16_t)CALL(Card_Attribute, card_a) - attribute_b;
}

/* compares two cards by their level, highest first */
GAME_FN(0x465520, CDECLCALL, int32_t, Compare_CardLevelDesc, (uint32_t *a, uint32_t *b))
{
    uint32_t kind_a = *a;
    uint16_t level_b = CALL(Card_Level, *b);
    return level_b - (uint16_t)CALL(Card_Level, kind_a);
}

/* compares the low 16 bits of the values returned by Card_SpellIcon for two pointers to card kinds */
GAME_FN(0x465560, CDECLCALL, int32_t, Compare_CardSpellIcon, (uint32_t *a, uint32_t *b))
{
    uint32_t card_a = *a;
    uint32_t card_b = *b;
    uint32_t icon_b = CALL(Card_SpellIcon, card_b);
    uint32_t icon_a = CALL(Card_SpellIcon, card_a);
    return (int32_t)((icon_a & 0xffff) - (icon_b & 0xffff));
}

/* qsort over 12-byte elements from..to inclusive, with the comparer the sort id asks for */
GAME_FN(0x465590, STDCALL, uint32_t, Sort_Entries, (uint32_t entries, uint32_t from, uint32_t to, uint32_t sort_id))
{
    CALL(Sort_GetComparer, sort_id, &sort_id);
    return CALL(Qsort_Sort, entries + from * 12, (to - from) + 1, 0xc, sort_id);
}

/* like DeckTable_SortList with a fixed range: 0xfffffffe first when flag is set, else 0xffffffff */
GAME_FN(0x4655d0, THISCALL, uint32_t, DeckTable_SortListSimple, (uint32_t self, uint32_t a, uint32_t b, uint32_t c, uint32_t flag))
{
    if ((uint8_t)flag != 0) {
        return CALL(DeckTable_SortList, self, a, b, c, 0xfffffffe, 0xffffffff, 0xffffffff, 0);
    }
    return CALL(DeckTable_SortList, self, a, b, c, 0xffffffff, 0xffffffff, 0xffffffff, 0);
}

/* how many references a list holds */
static int RefCount(Vector *list)
{
    int first = (int)list->first;
    if (first == 0)
        return 0;
    return ((int)list->last - first) >> 4;
}

/* the number a sort key reads from a card */
static int SortKey(int key, uint32_t card)
{
    uint32_t addr;

    switch (key) {
    case 1: addr = AT_Card_SortRank; break;
    case 2: addr = AT_Card_Attack; break;
    case 3: addr = AT_Card_Defense; break;
    case 4: addr = AT_Card_Type; break;
    case 5: addr = AT_Card_Attribute; break;
    case 6: addr = AT_Card_Level; break;
    case 7: addr = AT_Card_Frame; break;
    case 8: addr = AT_Card_SpellIcon; break;
    default: return 0;
    }
    return (int)(CALL_CDECL(addr, card) & 0xffff);
}

/* Sorts one of the deck lists and lays the row's tiles out in the new order. */
GAME_FN(0x465610, THISCALL, void, DeckTable_SortList, (DeckTable *table, int32_t row, uint32_t sort_id, int32_t list_sel, int32_t key, int32_t min_key, int32_t max_key, uint32_t recount)) {
    OwnedArray sorted;
    OwnedArray holder;
    uint32_t comparer = 0;
    Vector *list;
    uint32_t saved;
    int i, count;

    sorted.vtbl = ADDR(AutoArray_Vtable);
    sorted.data = NULL;
    sorted.owns = 0;

    if (list_sel == 0)
        list = &table->shown[row];
    else if (list_sel == 1)
        list = &table->all[row];
    else
        list = (Vector *)list_sel;

    if ((recount & 0xff) != 0 && list->first &&
        (int32_t)((uint32_t)(list->last - list->first) & 0xfffffff0u) > 0) {
        CardEntry *head = (CardEntry *)((SharedRef *)list->first)->obj;
        head->first = 0;
        i = 1;
        for (;;) {
            SharedRef *refs = (SharedRef *)list->first;
            CardEntry *prev, *cur;
            if (!refs)
                count = 0;
            else
                count = (int)((uint32_t)list->last - (uint32_t)refs) >> 4;
            if (i >= count)
                break;
            prev = (CardEntry *)refs[i - 1].obj;
            cur = (CardEntry *)refs[i].obj;
            i++;
            cur->first = prev->first + prev->count;
        }
    }

    if (list->first) {
        uint32_t n = (uint32_t)((int)(list->last - list->first) >> 4);
        if (n > 1) {
            uint32_t made = CALL(Mem_Alloc, n * sizeof(CardEntry));
            if (made != 0)
                CALL(Array_CallEach, made, sizeof(CardEntry), n, AT_CardEntry_Construct);
            else
                made = 0;

            holder.vtbl = ADDR(AutoArray_Vtable);
            holder.data = (void *)made;
            holder.owns = 1;
            CALL(OwnedArray_MoveFrom, &sorted, &holder);
            holder.vtbl = ADDR(AutoArray_Vtable);
            CALL(AutoArray_Free, &holder);

            saved = (uint32_t)sorted.data;
            {
                int idx = 0;
                for (;;) {
                    SharedRef *refs = (SharedRef *)list->first;
                    CardEntry *src, *dst;
                    if (!refs)
                        count = 0;
                    else
                        count = (int)((uint32_t)list->last - (uint32_t)refs) >> 4;
                    if (idx >= count)
                        break;
                    src = (CardEntry *)refs[idx].obj;
                    dst = (CardEntry *)saved + idx;
                    idx++;
                    dst->card = src->card;
                    dst->count = src->count;
                    dst->first = src->first;
                    saved = (uint32_t)sorted.data;
                }
                saved = (uint32_t)sorted.data;
            }

            {
                uint32_t entries = (uint32_t)sorted.data;
                int start = 0;
                int end;

                if (key == -2) {
                    /* sorts each run of cards that compare equal by the old order */
                    int next = 1;
                    CALL_THIS(AT_Sort_GetComparer, table, table->sort[row], &comparer);
                    for (;;) {
                        if (next >= RefCount(list))
                            break;
                        for (;;) {
                            uint32_t result;
                            if (next >= RefCount(list))
                                break;
                            result = CALL_CDECL(comparer, (CardEntry *)sorted.data + start,
                                (CardEntry *)sorted.data + next);
                            if (result != 0)
                                break;
                            next++;
                        }
                        CALL_THIS(AT_Sort_Entries, table, sorted.data, start, next - 1, sort_id);
                        start = next;
                        next++;
                    }
                } else if (key == -1) {
                    CALL_THIS(AT_Sort_Entries, table, sorted.data, 0, RefCount(list) - 1, sort_id);
                } else {
                    /* sorts only the cards whose key is from min_key to max_key */
                    int first = 0;
                    int offset = 0;
                    int value;

                    for (;;) {
                        if (first >= RefCount(list) - 1)
                            break;
                        value = SortKey(key, FIELD(uint32_t, sorted.data, offset));
                        if (value >= min_key)
                            break;
                        first++;
                        offset += 12;
                    }
                    start = first;
                    end = RefCount(list) - 1;
                    if (end > 0) {
                        int end_offset = end * 12;
                        do {
                            value = SortKey(key, FIELD(uint32_t, sorted.data, end_offset));
                            if (value <= max_key)
                                break;
                            end--;
                            end_offset -= 12;
                        } while (end > 0);
                    }
                    CALL_THIS(AT_Sort_GetComparer, table, key, &comparer);
                    CALL_THIS(AT_Sort_Entries, table, sorted.data, start, end, sort_id);
                }

                {
                    int idx = 0;
                    int ref_offset = 0;
                    CardEntry *src = (CardEntry *)entries;
                    for (;;) {
                        uint32_t base = FIELD(uint32_t, list, 4);
                        CardEntry *dst;
                        if (base == 0)
                            count = 0;
                        else
                            count = (int)(FIELD(uint32_t, list, 8) - base) >> 4;
                        if (count <= idx)
                            break;
                        dst = (CardEntry *)((SharedRef *)(base + ref_offset))->obj;
                        idx++;
                        ref_offset += 0x10;
                        dst->card = src->card;
                        dst->count = src->count;
                        dst->first = src->first;
                        src++;
                    }
                }
            }

            if (row != 3) {
                Vector *tiles = &table->rows[row];
                int tile_index = 0;
                int entry_offset = 0;

                for (;;) {
                    CardEntry *entry;
                    int copy_index;

                    if (tile_index >= RefCount(tiles))
                        break;
                    entry = (CardEntry *)((SharedRef *)(FIELD(uint32_t, list, 4) + entry_offset))->obj;
                    copy_index = 0;
                    if (entry->count > 0) {
                        uint32_t tile_refs = (uint32_t)&table->rows[row].first;
                        int tile_offset = tile_index << 4;
                        do {
                            uint32_t card = entry->card;
                            CardTile *tile;

                            copy_index++;
                            tile_index++;
                            tile = (CardTile *)((SharedRef *)(FIELD(uint32_t, tile_refs, 0) + tile_offset))->obj;
                            tile_offset += 0x10;
                            tile->card = card;
                            tile->sprite.card = card;
                            entry = (CardEntry *)((SharedRef *)(FIELD(uint32_t, list, 4) + entry_offset))->obj;
                        } while (copy_index < entry->count);
                    }
                    entry_offset += 0x10;
                }
            }
        }
    }

    table->sort[row] = sort_id;
    sorted.vtbl = ADDR(AutoArray_Vtable);
    if (sorted.data != NULL && sorted.owns != 0)
        CALL(Mem_Free, sorted.data);
}

GAME_FN(0x465c20, THISCALL, void, CardEntry_Construct, (CardEntry *self)) {
    self->card = -1;
    self->count = 0;
    self->first = -1;
}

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

/* refills shown[idx] from all[idx]: every entry when id is -1, otherwise the consecutive entries
 * from the first one with this card id on, stopping at the first that does not match */
GAME_FN(0x466010, THISCALL, void, DeckTable_FilterList, (DeckTable *self, int32_t idx, uint32_t id)) {
    Vector *shown = &self->shown[idx];
    Vector *all = &self->all[idx];
    SharedRef *new_last = (SharedRef *)CALL(Vector_AssignRefs, shown->last, shown->last, shown->first);
    CALL_THIS(AT_Vector_DestroyRefs, shown, new_last, shown->last);
    shown->last = (uint8_t *)new_last;

    if (id == 0xffffffff) {
        for (int32_t index = 0; ; index++) {
            SharedRef *entries = (SharedRef *)all->first;
            int32_t count = entries ? (int32_t)(all->last - (uint8_t *)entries) >> 4 : 0;
            if (index >= count) break;
            CALL(Vector8_InsertCopies, shown, shown->last, 1, &entries[index]);
        }
    } else {
        int32_t index = (int32_t)CALL(DeckTable_FindEntry, self, idx, 7, id, 1);
        for (;;) {
            SharedRef *entries = (SharedRef *)all->first;
            int32_t count = entries ? (int32_t)(all->last - (uint8_t *)entries) >> 4 : 0;
            if (index >= count) break;
            CardEntry *card_entry = (CardEntry *)entries[index].obj;
            uint32_t frame = CALL(Card_Frame, card_entry->card);
            if ((frame & 0xffff) != id) return;
            SharedRef *last = (SharedRef *)shown->last;
            SharedRef *match = (SharedRef *)all->first + index;
            if ((uint32_t)((int32_t)(shown->end - (uint8_t *)last) >> 4) < 1) {
                uint32_t ref_count = CALL(Vector_CountRefs, shown);
                uint32_t extra = ref_count <= 1 ? 1 : CALL(Vector_CountRefs, shown);
                uint32_t total = CALL(Vector_CountRefs, shown) + extra;
                uint32_t room = (int32_t)total < 0 ? 0 : total;
                SharedRef *buffer = (SharedRef *)CALL(Mem_Alloc, room << 4);
                SharedRef *insert_at = (SharedRef *)CALL_THIS(AT_Vector_CopyArrayRefs, shown, shown->first, last, buffer);
                CALL_THIS(AT_Vector_FillArrayRefs, shown, insert_at, 1, match);
                CALL_THIS(AT_Vector_CopyArrayRefs, shown, last, shown->last, insert_at + 1);
                CALL_THIS(AT_Vector_DestroyRefs, shown, shown->first, shown->last);
                CALL(Mem_Free, shown->first);
                shown->end = (uint8_t *)buffer + (total << 4);
                ref_count = CALL(Vector_CountRefs, shown);
                shown->first = (uint8_t *)buffer;
                shown->last = (uint8_t *)buffer + (ref_count + 1) * 16;
            } else {
                CALL_THIS(AT_Vector_CopyArrayRefs, shown, last, last, last + 1);
                SharedRef *moved_last = (SharedRef *)shown->last;
                CALL_THIS(AT_Vector_FillArrayRefs, shown, moved_last, 1 - ((int32_t)((uint8_t *)moved_last - (uint8_t *)last) >> 4), match);
                CALL(SharedRef_FillRange, last, shown->last, match);
                shown->last += 16;
            }
            index++;
        }
    }
}

/* calls the virtual method at index 1 of the tile being dragged out of the trunk */
GAME_FN(0x466d70, THISCALL, uint32_t, DeckTable_DropTrunkCard, (DeckTable *self, uint32_t arg))
{
    return VCALL(&self->trunk_card, 4);
}

/* applies the sort order picked in the dialog to the main, side and fusion rows, then notifies the object at this->dialog */
GAME_FN(0x466d80, THISCALL, void, DeckTable_ApplySort, (uint32_t self)) {
    uint32_t dialog = *(uint32_t *)(self + 0xa4c);
    if (*(uint32_t *)(dialog + 0xc4) == 4) {
        uint32_t sort_order = *(uint32_t *)(dialog + 0x668);
        if (sort_order != 0xffffffffu) {
            uint32_t sort_mode = 4;
            switch (sort_order) {
            case 0: sort_mode = 1; break;
            case 1: sort_mode = 2; break;
            case 2: sort_mode = 3; break;
            case 3: break;
            case 4: sort_mode = 5; break;
            case 5: sort_mode = 6; break;
            default: sort_mode = self; break; /* out of range the original keeps the this pointer here */
            }
            for (int row = 0; row < 3; row++) {
                uint32_t *slot = (uint32_t *)(self + 0x100) + row;
                if (sort_mode != *slot) {
                    if (sort_mode == 1) {
                        CALL(DeckTable_SortList, self, row, 1, 0, -1, -1, -1, 1);
                    } else {
                        CALL(DeckTable_SortList, self, row, 7, 0, -1, -1, -1, 1);
                        CALL(DeckTable_SortList, self, row, 1, 0, -2, -1, -1, 0);
                        CALL(DeckTable_SortList, self, row, sort_mode, 0, 7, 0, 6, 0);
                    }
                    *slot = sort_mode;
                    CALL(DeckTable_ArrangeRow, self, row, 0, 1);
                }
            }
        }
        uint32_t vtbl = *(uint32_t *)(self + 0xa48);
        CALL_THIS(*(uint32_t *)(vtbl + 4), self + 0xa48);
    }
}
