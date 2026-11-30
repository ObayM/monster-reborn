#include "../decomp.h"

/* MSVC CRT qsort shortsort: selection sort of [lo, hi] with element width and comparator */
GAME_FN(0x5c403d, CDECLCALL, void, Qsort_ShortSort_5c403d, (uint32_t lo, uint32_t hi, uint32_t width, uint32_t comp)) {
    uint32_t first;
    uint32_t max;
    uint32_t p;
    if (hi <= lo) {
        return;
    }
    first = lo + width;
    do {
        max = lo;
        p = first;
        while (p <= hi) {
            int32_t r = (int32_t)CALL_CDECL(comp, p, max);
            if (r > 0) {
                max = p;
            }
            p += width;
        }
        CALL_CDECL(0x5c408b, max, hi, width);
        hi -= width;
    } while (hi > lo);
}
