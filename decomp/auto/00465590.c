#include "../decomp.h"

/* calls a helper on the 4th arg (which may update it via pointer), then runs a cdecl routine over the 12-byte elements p1[p2..p3] */
GAME_FN(0x465590, STDCALL, uint32_t, Sort_Entries, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    CALL(Sort_GetComparer, p4, &p4);
    return CALL(Qsort_Sort, p1 + p2 * 12, (p3 - p2) + 1, 0xc, p4);
}
