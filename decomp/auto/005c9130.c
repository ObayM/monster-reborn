#include "../decomp.h"

/* strcspn: length of the initial segment of s1 containing no characters from s2 */
GAME_FN(0x5c9130, CDECLCALL, int32_t, Crt_StrSpanNotIn, (const uint8_t *s1, const uint8_t *s2)) {
    uint8_t set[32];
    int32_t n;
    uint32_t c;
    int i;
    for (i = 0; i < 32; i++) set[i] = 0;
    for (;;) {
        c = *s2;
        if (c == 0) break;
        s2++;
        set[c >> 3] |= (uint8_t)(1u << (c & 7));
    }
    n = -1;
    for (;;) {
        n++;
        c = *s1;
        if (c == 0) return n;
        s1++;
        if ((set[c >> 3] >> (c & 7)) & 1) return n;
    }
}
