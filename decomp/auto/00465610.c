#include "../types/asset_list.h"

static int ListCount_465610(uint32_t list)
{
    int first = FIELD(int, list, 4);
    if (first == 0)
        return 0;
    return (FIELD(int, list, 8) - first) >> 4;
}

/* the number a sort key reads from a card */
static int Key_465610(int key, uint32_t card)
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
GAME_FN(0x465610, THISCALL, void, DeckTable_SortList, (uint32_t self, int32_t row, uint32_t sort_id, int32_t list_sel, int32_t key, int32_t min_key, int32_t max_key, uint32_t recount)) {
    OwnedArray sorted;
    OwnedArray copy;
    uint32_t cmp = 0;
    uint32_t list;
    uint32_t savedPtr;
    int i, count;

    sorted.vtbl = ADDR(AutoArray_Vtable);
    sorted.data = NULL;
    sorted.owns = 0;

    if (list_sel == 0)
        list = (uint32_t)(row + 0xb) * 16 + self;
    else if (list_sel == 1)
        list = (uint32_t)(row + 7) * 16 + self;
    else
        list = (uint32_t)list_sel;

    if ((recount & 0xff) != 0 && FIELD(uint32_t, list, 4) != 0 &&
        (int32_t)((FIELD(uint32_t, list, 8) - FIELD(uint32_t, list, 4)) & 0xfffffff0u) > 0) {
        uint32_t first = FIELD(uint32_t, FIELD(uint32_t, list, 4), 4);
        FIELD(uint32_t, first, 8) = 0;
        i = 1;
        for (;;) {
            uint32_t base = FIELD(uint32_t, list, 4);
            uint32_t prev, cur;
            if (base == 0)
                count = 0;
            else
                count = (int)(FIELD(uint32_t, list, 8) - base) >> 4;
            if (i >= count)
                break;
            prev = FIELD(uint32_t, base, i * 16 - 12);
            cur = FIELD(uint32_t, base, i * 16 + 4);
            i++;
            FIELD(uint32_t, cur, 8) = FIELD(uint32_t, prev, 8) + FIELD(uint32_t, prev, 4);
        }
    }

    if (FIELD(uint32_t, list, 4) != 0) {
        uint32_t n = (uint32_t)((int)(FIELD(uint32_t, list, 8) - FIELD(uint32_t, list, 4)) >> 4);
        if (n > 1) {
            uint32_t entries = CALL(Mem_Alloc, n * 12);
            if (entries != 0)
                CALL(Array_CallEach, entries, 0xc, n, AT_CardEntry_Construct);
            else
                entries = 0;

            copy.vtbl = ADDR(AutoArray_Vtable);
            copy.data = (void *)entries;
            copy.owns = 1;
            CALL(OwnedArray_MoveFrom, (uint32_t)&sorted, (uint32_t)&copy);
            copy.vtbl = ADDR(AutoArray_Vtable);
            CALL(AutoArray_Free, (uint32_t)&copy);

            savedPtr = (uint32_t)sorted.data;
            {
                int idx = 0;
                int entry_offset = 0;
                int ref_offset = 0;
                for (;;) {
                    uint32_t base = FIELD(uint32_t, list, 4);
                    uint32_t src, dst;
                    if (base == 0)
                        count = 0;
                    else
                        count = (int)(FIELD(uint32_t, list, 8) - base) >> 4;
                    if (idx >= count)
                        break;
                    src = FIELD(uint32_t, base, ref_offset + 4);
                    dst = savedPtr + entry_offset;
                    idx++;
                    ref_offset += 0x10;
                    entry_offset += 0xc;
                    FIELD(uint32_t, dst, 0) = FIELD(uint32_t, src, 0);
                    FIELD(uint32_t, dst, 4) = FIELD(uint32_t, src, 4);
                    FIELD(uint32_t, dst, 8) = FIELD(uint32_t, src, 8);
                    savedPtr = (uint32_t)sorted.data;
                }
                savedPtr = (uint32_t)sorted.data;
            }

            {
                uint32_t entries = (uint32_t)sorted.data;
                int start = 0;
                int end;

                if (key == -2) {
                    int next = 1;
                    CALL_THIS(AT_Sort_GetComparer, self, FIELD(uint32_t, self, 0x100 + row * 4), (uint32_t)&cmp);
                    for (;;) {
                        if (next >= ListCount_465610(list))
                            break;
                        for (;;) {
                            uint32_t result;
                            if (next >= ListCount_465610(list))
                                break;
                            result = CALL_CDECL(cmp, (uint32_t)sorted.data + start * 12,
                                (uint32_t)sorted.data + next * 12);
                            if (result != 0)
                                break;
                            next++;
                        }
                        CALL_THIS(AT_Sort_Entries, self, (uint32_t)sorted.data, start, next - 1, sort_id);
                        start = next;
                        next++;
                    }
                } else if (key == -1) {
                    CALL_THIS(AT_Sort_Entries, self, (uint32_t)sorted.data, 0, ListCount_465610(list) - 1, sort_id);
                } else {
                    int first = 0;
                    int offset = 0;
                    int value;

                    for (;;) {
                        if (first >= ListCount_465610(list) - 1)
                            break;
                        value = Key_465610(key, FIELD(uint32_t, sorted.data, offset));
                        if (value >= min_key)
                            break;
                        first++;
                        offset += 12;
                    }
                    start = first;
                    end = ListCount_465610(list) - 1;
                    if (end > 0) {
                        int end_offset = end * 12;
                        do {
                            value = Key_465610(key, FIELD(uint32_t, sorted.data, end_offset));
                            if (value <= max_key)
                                break;
                            end--;
                            end_offset -= 12;
                        } while (end > 0);
                    }
                    CALL_THIS(AT_Sort_GetComparer, self, (uint32_t)key, (uint32_t)&cmp);
                    CALL_THIS(AT_Sort_Entries, self, (uint32_t)sorted.data, start, end, sort_id);
                }

                {
                    int idx = 0;
                    int ref_offset = 0;
                    uint32_t src = entries;
                    for (;;) {
                        uint32_t base = FIELD(uint32_t, list, 4);
                        uint32_t dst;
                        if (base == 0)
                            count = 0;
                        else
                            count = (int)(FIELD(uint32_t, list, 8) - base) >> 4;
                        if (count <= idx)
                            break;
                        dst = FIELD(uint32_t, base, ref_offset + 4);
                        idx++;
                        ref_offset += 0x10;
                        FIELD(uint32_t, dst, 0) = FIELD(uint32_t, src, 0);
                        FIELD(uint32_t, dst, 4) = FIELD(uint32_t, src, 4);
                        FIELD(uint32_t, dst, 8) = FIELD(uint32_t, src, 8);
                        src += 12;
                    }
                }
            }

            if (row != 3) {
                uint32_t tiles = (uint32_t)(row + 2) * 16 + self;
                int tile_index = 0;
                int entry_offset = 0;

                for (;;) {
                    uint32_t entry;
                    int copy_index;

                    if (tile_index >= ListCount_465610(tiles))
                        break;
                    entry = FIELD(uint32_t, FIELD(uint32_t, list, 4), entry_offset + 4);
                    copy_index = 0;
                    if (FIELD(int, entry, 4) > 0) {
                        uint32_t tile_refs = (uint32_t)row * 16 + self + 0x24;
                        int tile_offset = tile_index << 4;
                        do {
                            uint32_t card = FIELD(uint32_t, entry, 0);
                            uint32_t tile;

                            copy_index++;
                            tile_index++;
                            tile = FIELD(uint32_t, FIELD(uint32_t, tile_refs, 0), tile_offset + 4);
                            tile_offset += 0x10;
                            FIELD(uint32_t, tile, 0x50) = card;
                            FIELD(uint32_t, tile, 0x14) = card;
                            entry = FIELD(uint32_t, FIELD(uint32_t, list, 4), entry_offset + 4);
                        } while (copy_index < FIELD(int, entry, 4));
                    }
                    entry_offset += 0x10;
                }
            }
        }
    }

    FIELD(uint32_t, self, 0x100 + row * 4) = sort_id;
    sorted.vtbl = ADDR(AutoArray_Vtable);
    if (sorted.data != NULL && sorted.owns != 0)
        CALL(Mem_Free, sorted.data);
}
