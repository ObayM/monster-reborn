#include "../decomp.h"

/* fills a 256-byte buffer with random bytes after seeding the RNG with 0 (srand(0)) */
GAME_FN(0x558bf0, THISCALL, uint32_t, Buffer_FillRandom_558bf0, (uint8_t *self)) {
    CALL_CDECL(0x5c3bf5, 0);
    for (int32_t i = 0; i < 0x100; i++) {
        self[i] = (uint8_t)CALL_CDECL(0x5c3c02);
    }
    return (uint32_t)self;
}
