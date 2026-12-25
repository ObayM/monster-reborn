#include "../decomp.h"

/* calls SharedRef_CopyTile on each 0x10-byte element of an array */
GAME_FN(0x479260, STDCALL, void, Vector_FillTileRefs, (uint32_t base, uint32_t count, uint32_t owner)) {
    for (; count != 0; count--) {
        CALL(SharedRef_CopyTile, base, owner);
        base += 0x10;
    }
}
