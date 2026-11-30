#include "../decomp.h"

/* compares a counted string (ptr at +4, length at +8) against a NUL-terminated C string; returns -1, 0 or 1 */
GAME_FN(0x4138f0, THISCALL, int32_t, String_CompareCStr_4138f0, (void *self, const uint8_t *str)) {
    const uint8_t *data = FIELD(const uint8_t *, self, 4);
    uint32_t len = FIELD(uint32_t, self, 8);
    uint32_t slen = 0;
    while (str[slen] != 0) slen++;
    uint32_t n = (len < slen) ? len : slen;
    int32_t r = 0;
    uint32_t i;
    for (i = 0; i < n; i++) {
        if (data[i] != str[i]) {
            r = (data[i] < str[i]) ? -1 : 1;
            break;
        }
    }
    if (r == 0) {
        if (len < slen) return -1;
        r = (len != slen) ? 1 : 0;
    }
    return r;
}
