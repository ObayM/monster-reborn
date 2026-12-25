#include "../types/std.h"

/* std::string-style compare(pos, n, s, len): compares a substring against a buffer */
GAME_FN(0x4796e0, THISCALL, uint32_t, String_CompareSub, (String *self, uint32_t pos, uint32_t n, const uint8_t *s, uint32_t len)) {
    if (self->length < pos) {
        CALL(String_ThrowOutOfRange);
    }
    uint32_t avail = self->length - pos;
    if (avail < n) {
        n = avail;
    }
    uint32_t count = (n < len) ? n : len;
    const uint8_t *p = self->text ? (const uint8_t *)self->text + pos : (const uint8_t *)0;
    uint32_t res = 0;
    while (count != 0) {
        uint8_t a = *p, b = *s;
        if (a != b) {
            res = (a < b) ? 0xffffffffu : 1u;
            break;
        }
        p++;
        s++;
        count--;
    }
    if (res != 0) {
        return res;
    }
    if (n < len) {
        return 0xffffffffu;
    }
    return (n != len) ? 1u : 0u;
}
