#include "../decomp.h"

/* calls SharedRef_CopyPanel on each 0x10-byte element of an array */
GAME_FN(0x479340, STDCALL, void, Vector_FillPanelRefs, (uint32_t base, uint32_t count, uint32_t list)) {
    for (; count != 0; count--) {
        CALL(SharedRef_CopyPanel, base, list);
        base += 0x10;
    }
}
