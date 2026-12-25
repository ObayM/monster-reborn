#include "../decomp.h"

/* strcspn: length of the initial part of str that contains no character from reject */
GAME_FN(0x5c9130, CDECLCALL, int32_t, Crt_StrSpanNotIn, (const uint8_t *str, const uint8_t *reject)) {
    uint8_t seen[32];
    int32_t count;
    uint32_t c;
    int i;
    for (i = 0; i < 32; i++) seen[i] = 0;
    for (;;) {
        c = *reject;
        if (c == 0) break;
        reject++;
        seen[c >> 3] |= (uint8_t)(1u << (c & 7));
    }
    count = -1;
    for (;;) {
        count++;
        c = *str;
        if (c == 0) return count;
        str++;
        if ((seen[c >> 3] >> (c & 7)) & 1) return count;
    }
}
