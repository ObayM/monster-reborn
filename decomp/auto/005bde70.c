#include "../decomp.h"

/* appends a string at the end of another. Small numbers name a dialog's text */
GAME_FN(0x5bde70, CDECLCALL, uint32_t, Text_Append, (uint32_t dst, uint32_t src)) {
    uint32_t s = src;
    if ((s & 0xfffe0000u) == 0) {
        s = CALL(Dialog_Text, s);
    }

    uint8_t *from = (uint8_t *)s;
    uint32_t count = 0;
    while (*from != 0) {
        ++from;
        ++count;
    }
    ++count;

    uint8_t *to = (uint8_t *)dst;
    while (*to != 0) {
        ++to;
    }

    from = (uint8_t *)s;
    uint32_t dwords = count >> 2;
    for (uint32_t i = 0; i < dwords; ++i) {
        uint32_t word = FIELD(uint32_t, from, 0);
        FIELD(uint32_t, to, 0) = word;
        from += 4;
        to += 4;
    }

    uint32_t bytes = count & 3;
    for (uint32_t i = 0; i < bytes; ++i) {
        *to++ = *from++;
    }

    return 0;
}
