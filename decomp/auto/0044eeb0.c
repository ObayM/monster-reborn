#include "../decomp.h"

/* copies the dword range [first, last) to dest, skipping null dest slots; returns the advanced dest */
GAME_FN(0x44eeb0, STDCALL, uint32_t *, UninitCopyDwords_44eeb0, (uint32_t *first, uint32_t *last, uint32_t *dest)) {
    if (first == last) {
        return dest;
    }
    do {
        if (dest != NULL) {
            *dest = *first;
        }
        first++;
        dest++;
    } while (first != last);
    return dest;
}
