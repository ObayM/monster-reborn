#include "../decomp.h"

/* Counts nonzero results from 2x11 callbacks in the selected card table entry. */
GAME_FN(0x59dca0, CDECLCALL, int32_t, sub_59dca0, (uint32_t ptr)) {
    int32_t tableIndex;
    uint32_t callback;
    int32_t count;

    tableIndex = (int32_t)CALL_CDECL(0x59dbe0, (uint32_t)*(uint16_t *)ptr);
    if (tableIndex < 0) {
        return 0;
    }

    callback = *(uint32_t *)(uintptr_t)(0x5ed0b0 + (uint32_t)tableIndex * 0x18);
    if (callback == 0) {
        return 0;
    }

    count = 0;
    for (uint32_t outer = 0; outer < 2; outer++) {
        for (uint32_t inner = 0; inner <= 0xa; inner++) {
            uint32_t arg = (inner << 8) | outer;
            if (CALL_CDECL(callback, ptr, arg) != 0) {
                count++;
            }
        }
    }

    return count;
}
