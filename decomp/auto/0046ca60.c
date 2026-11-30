#include "../decomp.h"

/* sets flag at slot[idx] from (arg != 0), formats "%2d" into a 16-byte buffer, then calls a method with that buffer + arg */
GAME_FN(0x46ca60, THISCALL, uint32_t, sub_46ca60_46ca60, (uint8_t *self, int32_t idx, uint32_t val)) {
    struct { uint32_t w[4]; uint32_t v; } s;
    uint32_t slot;
    uint8_t *esi = self + idx * 0xd8;
    s.v = val;
    slot = (uint32_t)(uintptr_t)s.w;
    FIELD(uint8_t, esi, 0x3cec) = (val != 0) ? 1 : 0;
    CALL_THIS(0x40e960, s.w, 0x5ec404, &slot);
    return CALL_THIS(0x46fc10, esi + 0x3ce8, s.w[0], s.w[1], s.w[2], s.w[3], s.v);
}
