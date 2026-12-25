#include "../decomp.h"

/* The C library's qsort: quicksort with an explicit stack, short ranges go to the short sort. */
GAME_FN(0x5c3ee9, CDECLCALL, void, Qsort_Sort, (uint32_t base, uint32_t count, uint32_t width, uint32_t compare)) {
    uint32_t low_stack[30];
    uint32_t high_stack[30];
    uint32_t *low_top, *high_top;
    int32_t depth;
    uint32_t low, high, up, down, size;

    if (count < 2 || width == 0) {
        return;
    }
    depth = 0;
    high = base + (count - 1) * width;
    low = base;
    high_top = high_stack;
    low_top = low_stack;
sort_range:
    size = (high - low) / width + 1;
    if (size > 8) {
        CALL(Mem_SwapBytes, (size >> 1) * width + low, low, width);
        up = low;
        down = high + width;
        do {
            up += width;
        } while (up <= high && (int32_t)CALL_CDECL(compare, up, low) <= 0);
        do {
            down -= width;
        } while (down > low && (int32_t)CALL_CDECL(compare, down, low) >= 0);
        while (down >= up) {
            CALL(Mem_SwapBytes, up, down, width);
            do {
                up += width;
            } while (up <= high && (int32_t)CALL_CDECL(compare, up, low) <= 0);
            do {
                down -= width;
            } while (down > low && (int32_t)CALL_CDECL(compare, down, low) >= 0);
        }
        CALL(Mem_SwapBytes, low, down, width);

        if ((int32_t)((down - low) - 1) >= (int32_t)(high - up)) {
            if (low + width < down) {
                depth++;
                *low_top = low;
                *high_top = down - width;
                high_top++;
                low_top++;
            }
            if (up < high) {
                low = up;
                goto sort_range;
            }
        } else {
            if (up < high) {
                depth++;
                *low_top = up;
                *high_top = high;
                high_top++;
                low_top++;
            }
            if (low + width < down) {
                high = down - width;
                goto sort_range;
            }
        }
    } else {
        CALL(Qsort_ShortSort, low, high, width, compare);
    }
    depth--;
    low_top--;
    high_top--;
    if (depth < 0) {
        return;
    }
    low = *low_top;
    high = *high_top;
    goto sort_range;
}
