#include "../decomp.h"

/* copies a string, returns its length including the terminator. Small numbers name a dialog's text */
GAME_FN(0x5bde30, CDECLCALL, uint32_t, Text_Copy, (char *dst, char *src)) {
    uint32_t s = (uint32_t)src;
    if ((s & 0xfffe0000u) == 0) {
        s = CALL(Dialog_Text, s);
    }

    uint32_t length = 0;
    while (((const volatile uint8_t *)s)[length] != 0) {
        length++;
    }
    length++;

    uint32_t dwords = length >> 2;
    uint32_t offset = dwords << 2;
    const volatile uint8_t *from = (const volatile uint8_t *)s;

    for (uint32_t i = 0; i < dwords; i++) {
        ((volatile uint32_t *)dst)[i] = ((const volatile uint32_t *)s)[i];
    }
    for (uint32_t i = 0; i < (length & 3); i++) {
        ((volatile uint8_t *)dst)[offset + i] = from[offset + i];
    }

    return length;
}
