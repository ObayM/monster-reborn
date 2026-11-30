#include "../decomp.h"

/* destroys a vector of 8-byte entries (flag byte + owned pointer), frees the buffer and resets it */
GAME_FN(0x4941c0, THISCALL, void, Vector_FreeEntries_4941c0, (uint8_t *self)) {
    uint8_t *end = FIELD(uint8_t *, self, 8);
    uint8_t *cur;
    for (cur = FIELD(uint8_t *, self, 4); cur != end; cur += 8) {
        if (*cur != 0) {
            CALL_CDECL(0x54a2d0, FIELD(uint32_t, cur, 4));
        }
    }
    CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 4));
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
}
