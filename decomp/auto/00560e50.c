#include "../decomp.h"

GAME_FN(0x560e50, THISCALL, uint32_t, TextImage_Init, (uint32_t *self)) {
    CALL(OwnerHolder_Ctor, self);
    CALL(sub_544940, (uint8_t *)self + 0xc);
    FIELD(uint32_t, self, 0x0) = 0x5db48c;
    FIELD(uint32_t, self, 0x58) = 0;
    FIELD(uint32_t, self, 0x5c) = 0;
    FIELD(uint8_t, self, 0x60) = 0;
    CALL(Object_SetByte58, FIELD(uint32_t, self, 0x8), 1);
    return (uint32_t)self;
}
