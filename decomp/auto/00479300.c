#include "../decomp.h"

/* copies a range of 0x10-byte panel elements [src,end) into dest, returning the end of the written range */
GAME_FN(0x479300, STDCALL, uint32_t, Vector_CopyPanelRefs, (uint32_t src, uint32_t end, uint32_t dest)) {
    for (; src != end; src += 0x10, dest += 0x10) {
        CALL(SharedRef_CopyPanel, dest, src);
    }
    return dest;
}
