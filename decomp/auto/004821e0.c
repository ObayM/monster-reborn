#include "../decomp.h"

/* looks up an entry by length-prefixed string key in a 16-byte-stride table, releasing the refcounted key string on exit */
GAME_FN(0x4821e0, THISCALL, uint32_t, StringTable_Find_4821e0, (uint32_t this_, uint32_t unused, uint8_t *key, uint32_t keylen, uint32_t unused2)) {
    uint32_t it = FIELD(uint32_t, this_, 0x14);
    uint32_t end = FIELD(uint32_t, this_, 0x18);
    uint32_t result = 0;

    while (it != end) {
        uint32_t e = FIELD(uint32_t, it, 4);
        const uint8_t *s = key ? key : (const uint8_t *)0x5da40c;
        uint32_t len = FIELD(uint32_t, e, 0xc);
        const uint8_t *data = FIELD(const uint8_t *, e, 8);
        uint32_t n = keylen;
        int32_t cmp = 0;
        if (len < n) n = len;
        while (n != 0) {
            uint8_t a = *data, b = *s;
            if (a != b) {
                cmp = (a < b) ? -1 : 1;
                break;
            }
            data++; s++; n--;
        }
        if (cmp == 0 && len >= keylen && len == keylen) {
            result = FIELD(uint32_t, e, 0);
            break;
        }
        it += 0x10;
    }

    if (key) {
        uint8_t b = key[-1];
        if (b == 0 || b == 0xff) {
            CALL_CDECL(0x54a2d0, key - 1);
        } else {
            key[-1] = (uint8_t)(b - 1);
        }
    }
    return result;
}
