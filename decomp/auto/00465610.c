#include "../types/asset_list.h"
#include "../types/card_tile.h"
#include "../types/deck_table.h"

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
