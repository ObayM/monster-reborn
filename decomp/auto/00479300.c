#include "../decomp.h"

/* copies a range of 16-byte elements (dest p3, source p1..p2), returning the advanced destination */
GAME_FN(0x479300, STDCALL, uint32_t, Vector_CopyPanelRefs, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    if (p1 == p2) {
        return p3;
    }
    do {
        CALL(SharedRef_CopyPanel, p3, p1);
        p1 += 0x10;
        p3 += 0x10;
    } while (p1 != p2);
    return p3;
}
