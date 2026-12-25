#include "../decomp.h"

/* calls helper on each 0x10-byte element of an array */
GAME_FN(0x479260, STDCALL, void, Vector_FillTileRefs, (uint32_t base, uint32_t count, uint32_t arg)) {
    if (count == 0) return;
    do {
        CALL(SharedRef_CopyTile, base, arg);
        base += 0x10;
        count--;
    } while (count != 0);
}
