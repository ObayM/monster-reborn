#include "../decomp.h"

/* Releases a refcounted buffer and three members at this+0x94..0x9c, resets and
   tears down the embedded container at this+0x14, then runs its cleanup. */
GAME_FN(0x455ed0, THISCALL, uint32_t, sub_455ed0_455ed0, (uint8_t *self)) {
    uint8_t *base = self + 0x14;

    uint32_t p = FIELD(uint32_t, self, 0x94);
    if (p != 0) {
        uint8_t *ref = (uint8_t *)(p - 1);
        uint8_t c = *ref;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, ref);
        } else {
            *ref = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x9c) = 0;

    FIELD(uint32_t, self, 0x14) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), base, 0x7fffffff);

    uint32_t begin = FIELD(uint32_t, self, 0x74);
    uint32_t end   = FIELD(uint32_t, self, 0x78);
    uint32_t i;
    for (i = begin; i != end; i += 8) {
        CALL_THIS(0x40f0a0, (uint8_t *)i, 0);
    }
    FIELD(uint32_t, self, 0x78) = begin;

    for (i = FIELD(uint32_t, self, 0x74); i != begin; i += 8) {
        CALL_THIS(0x40f0a0, (uint8_t *)i, 0);
    }

    uint32_t buf = FIELD(uint32_t, self, 0x74);
    CALL_CDECL(0x54a2d0, buf);
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x7c) = 0;

    CALL_THIS(0x549630, base);
    return CALL_THIS(0x45cfe0, self);
}
