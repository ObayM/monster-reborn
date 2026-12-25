#include "../decomp.h"

/* MSVC CRT qsort core: quicksort with explicit stack, insertion/short sort for <= 8 elements */
GAME_FN(0x5c3ee9, CDECLCALL, void, Qsort_5c3ee9, (uint32_t base, uint32_t num, uint32_t width, uint32_t comp)) {
    uint32_t lostk_arr[30];
    uint32_t histk_arr[30];
    uint32_t *lostk, *histk;
    int32_t stkptr;
    uint32_t lo, hi, loguy, higuy, size;

    if (num < 2 || width == 0) return;
    stkptr = 0;
    hi = base + (num - 1) * width;
    lo = base;
    histk = histk_arr;
    lostk = lostk_arr;
top:
    size = (hi - lo) / width + 1;
    if (size > 8) {
        CALL(MemSwap_5c408b, (size >> 1) * width + lo, lo, width);
        loguy = lo;
        higuy = hi + width;
        for (;;) {
            loguy += width;
            if (loguy > hi) break;
            if ((int32_t)CALL_CDECL(comp, loguy, lo) <= 0) continue;
            break;
        }
        for (;;) {
            higuy -= width;
            if (higuy <= lo) break;
            if ((int32_t)CALL_CDECL(comp, higuy, lo) >= 0) continue;
            break;
        }
        for (;;) {
            if (higuy >= loguy) {
                CALL(MemSwap_5c408b, loguy, higuy, width);
                for (;;) {
                    loguy += width;
                    if (loguy > hi) break;
                    if ((int32_t)CALL_CDECL(comp, loguy, lo) <= 0) continue;
                    break;
                }
                for (;;) {
                    higuy -= width;
                    if (higuy <= lo) break;
                    if ((int32_t)CALL_CDECL(comp, higuy, lo) >= 0) continue;
                    break;
                }
                continue;
            }
            break;
        }
        CALL(MemSwap_5c408b, lo, higuy, width);
        if ((int32_t)((higuy - lo) - 1) >= (int32_t)(hi - loguy)) {
            if (lo + width < higuy) {
                stkptr++;
                *lostk = lo;
                *histk = higuy - width;
                histk++;
                lostk++;
            }
            if (loguy < hi) {
                lo = loguy;
                goto top;
            }
        } else {
            if (loguy < hi) {
                stkptr++;
                *lostk = loguy;
                *histk = hi;
                histk++;
                lostk++;
            }
            if (lo + width < higuy) {
                hi = higuy - width;
                goto top;
            }
        }
    } else {
        CALL(Qsort_ShortSort, lo, hi, width, comp);
    }
    stkptr--;
    lostk--;
    histk--;
    if (stkptr < 0) return;
    lo = *lostk;
    hi = *histk;
    goto top;
}
