#include "../decomp.h"

/* std::string-style compare(pos, n, const char *s, len): compares a substring against a buffer */
GAME_FN(0x4796e0, THISCALL, uint32_t, String_CompareSub, (uint8_t *self, uint32_t pos, uint32_t n, const uint8_t *s, uint32_t len)) {
    uint32_t size = FIELD(uint32_t, self, 8);
    uint8_t *data;
    const uint8_t *p;
    uint32_t cnt, rem, res;

    if (size < pos) {
        CALL(String_ThrowOutOfRange);
    }
    rem = FIELD(uint32_t, self, 8) - pos;
    if (rem < n) {
        n = rem;
    }
    cnt = (n < len) ? n : len;
    data = FIELD(uint8_t *, self, 4);
    p = data ? data + pos : (const uint8_t *)0;
    res = 0;
    while (cnt != 0) {
        uint8_t a = *p, b = *s;
        if (a != b) {
            res = (a < b) ? 0xffffffffu : 1u;
            break;
        }
        p++;
        s++;
        cnt--;
    }
    if (res == 0) {
        if (n < len) {
            return 0xffffffffu;
        }
        res = (n != len) ? 1u : 0u;
    }
    return res;
}
