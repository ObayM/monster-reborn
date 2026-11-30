#include "../decomp.h"

/* fills count consecutive dwords starting at dst with *src, skipping NULL slots */
GAME_FN(0x44eee0, STDCALL, void, FillDwords_44eee0, (uint32_t *dst, uint32_t count, uint32_t *src)) {
    uint32_t i;
    if (count == 0) {
        return;
    }
    for (i = count; i != 0; i--) {
        if (dst) {
            *dst = *src;
        }
        dst++;
    }
}
