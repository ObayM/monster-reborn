#include "../decomp.h"

/* per-frame update of a two-bit input state: decrements a counter, saves previous bits, polls and latches new bits */
GAME_FN(0x54b100, THISCALL, uint32_t, sub_54b100_54b100, (uint8_t *self)) {
    if (FIELD(uint32_t, self, 0x1c) != 0) {
        FIELD(uint32_t, self, 0x1c) = FIELD(uint32_t, self, 0x1c) - 1;
    }
    uint8_t d = FIELD(uint8_t, self, 0xd);
    uint8_t c = FIELD(uint8_t, self, 0xc);
    FIELD(uint8_t, self, 0x7) = d;
    FIELD(uint8_t, self, 0x6) = c;
    uint32_t r = CALL_THIS(0x54af60, self, self + 0x14, self + 0x18, self + 0x10);
    if (r != 0) {
        FIELD(uint8_t, self, 0xd) = 0;
        FIELD(uint8_t, self, 0xc) = 0;
        return 1;
    }
    uint32_t v = FIELD(uint32_t, self, 0x10);
    FIELD(uint8_t, self, 0xc) = (uint8_t)(v & 1);
    FIELD(uint8_t, self, 0xd) = (uint8_t)((v >> 1) & 1);
    return 0;
}
