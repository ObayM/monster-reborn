#include "../decomp.h"

GAME_FN(0x564860, THISCALL, uint8_t *, TextSprite_Init, (uint8_t *self)) {
    CALL(sub_4a9cc0, self);
    CALL(sub_544940, self + 0x80);
    FIELD(uint32_t, self, 0) = 0x5da90c;
    FIELD(uint32_t, self, 0xcc) = 0;
    FIELD(uint32_t, self, 0xd0) = 0;
    FIELD(uint32_t, self, 0xd8) = 0;
    FIELD(uint8_t, self, 0xd4) = 0;
    return self;
}
