#include "../decomp.h"

/* qsort over 12-byte elements from..to inclusive, with the comparer the sort id asks for */
GAME_FN(0x465590, STDCALL, uint32_t, Sort_Entries, (uint32_t entries, uint32_t from, uint32_t to, uint32_t sort_id))
{
    CALL(Sort_GetComparer, sort_id, &sort_id);
    return CALL(Qsort_Sort, entries + from * 12, (to - from) + 1, 0xc, sort_id);
}
