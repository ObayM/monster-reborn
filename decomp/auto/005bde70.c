#include "../decomp.h"

/* Appends a (possibly ID-resolved) source string to a destination string. */
GAME_FN(0x5bde70, CDECLCALL, uint32_t, StrCat_5bde70, (uint32_t dst, uint32_t src)) {
    uint32_t s = src;
    if ((s & 0xfffe0000u) == 0) {
        s = CALL_CDECL(0x402560, s);
    }

    uint8_t *sp = (uint8_t *)s;
    uint32_t count = 0;
    while (*sp != 0) {
        ++sp;
        ++count;
    }
    ++count;

    uint8_t *dp = (uint8_t *)dst;
    while (*dp != 0) {
        ++dp;
    }

    sp = (uint8_t *)s;
    uint32_t dwords = count >> 2;
    for (uint32_t i = 0; i < dwords; ++i) {
        uint32_t v = FIELD(uint32_t, sp, 0);
        FIELD(uint32_t, dp, 0) = v;
        sp += 4;
        dp += 4;
    }

    uint32_t bytes = count & 3;
    for (uint32_t i = 0; i < bytes; ++i) {
        *dp++ = *sp++;
    }

    return 0;
}
