#include "../decomp.h"

typedef struct SmartObj {
    uint32_t tag;    /* 0x00 */
    uint32_t ptr;    /* 0x04 */
    uint8_t owned;   /* 0x08 */
    uint8_t pad[3];  /* 0x09 */
} SmartObj;
_Static_assert(offsetof(SmartObj, ptr) == 4 && offsetof(SmartObj, owned) == 8 && sizeof(SmartObj) == 12, "SmartObj");

/* Reads one card property, selected by the sort order minus one. */
static uint32_t ExtractAt(uint32_t field, uint32_t card_addr)
{
    switch (field) {
    case 0: return CALL(Card_SortRank, *(volatile uint32_t *)card_addr) & 0xffffu;
    case 1: return CALL(Card_Attack, *(volatile uint32_t *)card_addr) & 0xffffu;
    case 2: return CALL(Card_Defense, *(volatile uint32_t *)card_addr) & 0xffffu;
    case 3: return CALL(Card_Type, *(volatile uint32_t *)card_addr) & 0xffffu;
    case 4: return CALL(Card_Attribute, *(volatile uint32_t *)card_addr) & 0xffffu;
    case 5: return CALL(Card_Level, *(volatile uint32_t *)card_addr) & 0xffffu;
    case 6: return CALL(Card_Frame, *(volatile uint32_t *)card_addr) & 0xffffu;
    case 7: return CALL(Card_SpellIcon, *(volatile uint32_t *)card_addr) & 0xffffu;
    default: return 0;
    }
}

/* Finds an entry by sort field; the last argument first selects the row vector, then receives the comparator. */
GAME_FN(0x465c40, THISCALL, int32_t, DeckTable_FindEntry,
        (uint32_t table, uint32_t row, uint32_t sort_order, uint32_t wanted, uint32_t list_or_comparer))
{
    SmartObj entries_owner, temp_owner;
    uint32_t list_addr;
    uint8_t *list;
    int32_t count;
    uint32_t allocation, array_ptr, sort_field, value;
    int32_t run_start, pos;

    entries_owner.tag = ADDR(AutoArray_Vtable);
    entries_owner.ptr = 0;
    entries_owner.owned = 0;

    list_addr = row;
    if (list_or_comparer == 0) {
        list_addr = table + (row + 0xb) * 0x10;
    } else if (list_or_comparer == 1) {
        list_addr = table + (row + 7) * 0x10;
    }
    list = (uint8_t *)list_addr;

    {
        uint32_t first = *(uint32_t *)(list + 4);
        if (first == 0) count = 0;
        else count = (int32_t)(*(uint32_t *)(list + 8) - first) >> 4;
    }

    allocation = (uint32_t)CALL(Mem_Alloc, (uint32_t)count * 12u);
    if (allocation == 0) {
        array_ptr = 0;
    } else {
        int32_t last = (int32_t)((uint32_t)count - 1u);
        if (last >= 0) {
            uint32_t remaining = (uint32_t)last + 1u;
            uint32_t slot = allocation;
            do {
                CALL(CardEntry_Construct, (void *)slot);
                slot += 0xc;
            } while (--remaining != 0);
        }
        array_ptr = allocation;
    }

    array_ptr = (uint32_t)CALL(AutoArray_Construct, (void *)&temp_owner, array_ptr);
    CALL(OwnedArray_MoveFrom, (void *)&entries_owner, array_ptr);

    temp_owner.tag = ADDR(AutoArray_Vtable);
    CALL(AutoArray_Free, (void *)&temp_owner);

    {
        int32_t i = 0;
        uint32_t source_offset = 0;
        uint32_t dest_offset = 0;
        for (;;) {
            uint32_t first = *(uint32_t *)(list + 4);
            if (first == 0) count = 0;
            else count = (int32_t)(*(uint32_t *)(list + 8) - first) >> 4;
            if (i >= count) break;
            uint32_t source = *(uint32_t *)((uint8_t *)first + source_offset + 4);
            uint32_t dest = entries_owner.ptr + dest_offset;
            i++;
            source_offset += 0x10;
            *(uint32_t *)(dest + 0) = *(uint32_t *)(source + 0);
            dest_offset += 0xc;
            *(uint32_t *)(dest + 4) = *(uint32_t *)(source + 4);
            *(uint32_t *)(dest + 8) = *(uint32_t *)(source + 8);
        }
    }

    CALL_THIS(AT_Sort_GetComparer, (void *)table, sort_order, (uint32_t)&list_or_comparer);

    sort_field = sort_order - 1u;
    value = ExtractAt(sort_field, entries_owner.ptr);
    if (value == wanted) {
        entries_owner.tag = ADDR(AutoArray_Vtable);
        CALL(AutoArray_Free, (void *)&entries_owner);
        return 0;
    }

    run_start = 0;
    pos = 1;
    for (;;) {
        uint32_t first = *(uint32_t *)(list + 4);
        if (first == 0) count = 0;
        else count = (int32_t)(*(uint32_t *)(list + 8) - first) >> 4;
        if (pos >= count) break;

        for (;;) {
            uint32_t first2 = *(uint32_t *)(list + 4);
            if (first2 == 0) count = 0;
            else count = (int32_t)(*(uint32_t *)(list + 8) - first2) >> 4;
            if (pos >= count) break;
            if ((uint32_t)CALL_CDECL(list_or_comparer,
                    entries_owner.ptr + (uint32_t)run_start * 12u,
                    entries_owner.ptr + (uint32_t)pos * 12u) != 0)
                break;
            pos++;
        }

        value = ExtractAt(sort_field, entries_owner.ptr + (uint32_t)pos * 12u);
        if (value == wanted) break;
        run_start = pos;
        pos++;
    }

    {
        uint32_t entries = entries_owner.ptr;
        entries_owner.tag = ADDR(AutoArray_Vtable);
        if (entries != 0 && entries_owner.owned != 0) {
            CALL(Mem_Free, entries);
        }
    }
    return pos;
}
