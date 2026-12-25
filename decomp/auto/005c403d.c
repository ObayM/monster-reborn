#include "../decomp.h"

/* MSVC CRT qsort shortsort: selection sort of [lo, hi] with element width and comparator */
GAME_FN(0x5c403d, CDECLCALL, void, Qsort_ShortSort, (uint32_t lo, uint32_t hi, uint32_t width, uint32_t comp)) {
    uint32_t first, max, p;

    if (hi <= lo) return;
    first = lo + width;
    do {
        max = lo;
        for (p = first; p <= hi; p += width)
            if ((int32_t)CALL_CDECL(comp, p, max) > 0) max = p;
        CALL(Mem_SwapBytes, max, hi, width);
        hi -= width;
    } while (hi > lo);
}
