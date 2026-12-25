#include "../decomp.h"

/* calls helper on each 16-byte element of an array */
GAME_FN(0x40c890, STDCALL, void, SharedRef_FillEffect, (uint32_t base, uint32_t count, uint32_t arg)) {
    uint32_t i;
    if (count == 0) return;
    for (i = count; i != 0; i--) {
        CALL(SharedRef_CopyEffect, base, arg);
        base += 0x10;
    }
}
