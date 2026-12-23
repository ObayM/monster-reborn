#include "../decomp.h"

/* copies a null-terminated string after resolving small source values as game indices */
GAME_FN(0x5bde30, CDECLCALL, uint32_t, Str_CopyResolveIndex_5bde30, (char *dst, char *src)) {
    uint32_t s = (uint32_t)src;
    if ((s & 0xfffe0000u) == 0) {
        s = CALL_CDECL(0x402560, s);
    }

    uint32_t n = 0;
    while (((const volatile uint8_t *)s)[n] != 0) {
        n++;
    }
    n++;

    uint32_t dwords = n >> 2;
    uint32_t offset = dwords << 2;
    uint32_t i;

    for (i = 0; i < dwords; i++) {
        ((volatile uint32_t *)dst)[i] = ((const volatile uint32_t *)s)[i];
    }
    for (i = 0; i < (n & 3); i++) {
        ((volatile uint8_t *)dst)[offset + i] = ((const volatile uint8_t *)s)[offset + i];
    }

    return n;
}
