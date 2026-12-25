#include "../decomp.h"

/* constructs a text sprite: Surface base with its own vtable, an embedded Font and the mode fields behind it */
GAME_FN(0x564860, THISCALL, uint8_t *, TextSprite_Init, (uint8_t *self)) {
    CALL(Surface_Construct, self);
    CALL(Font_Construct, self + 0x80);
    FIELD(uint32_t, self, 0) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);
    FIELD(uint32_t, self, 0xcc) = 0;
    FIELD(uint32_t, self, 0xd0) = 0;
    FIELD(uint32_t, self, 0xd8) = 0;
    FIELD(uint8_t, self, 0xd4) = 0;
    return self;
}
