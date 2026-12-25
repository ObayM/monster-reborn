#include "../decomp.h"

/* copies an array of 16-byte elements, returns the advanced destination pointer */
GAME_FN(0x4a7bc0, STDCALL, uint32_t, Vector_CopyRectRefs, (uint32_t src, uint32_t end, uint32_t dst)) {
    uint32_t d;
    if (src == end) {
        return dst;
    }
    d = dst;
    do {
        if (d != 0) {
            FIELD(uint32_t, (void *)d, 0) = FIELD(uint32_t, (void *)src, 0);
            FIELD(uint32_t, (void *)d, 4) = FIELD(uint32_t, (void *)src, 4);
            FIELD(uint32_t, (void *)d, 8) = FIELD(uint32_t, (void *)src, 8);
            FIELD(uint32_t, (void *)d, 0xc) = FIELD(uint32_t, (void *)src, 0xc);
        }
        src += 0x10;
        d += 0x10;
    } while (src != end);
    return d;
}
