#include "../decomp.h"

/* copies 16-byte elements from [first, last) to dest via per-element copy helper; returns end of dest */
GAME_FN(0x544340, STDCALL, uint32_t, SharedRef_CopyArchiveRange, (uint32_t first, uint32_t last, uint32_t dest)) {
    if (first == last) {
        return dest;
    }
    do {
        CALL(SharedRef_CopyArchive, dest, first);
        first += 0x10;
        dest += 0x10;
    } while (first != last);
    return dest;
}
