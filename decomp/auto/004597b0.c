#include "../decomp.h"

/* initializes a record: stores the high byte of its own address, clears three dwords */
GAME_FN(0x4597b0, THISCALL, void, Vector_ConstructElement, (uint8_t *self)) {
    *self = (uint8_t)((uint32_t)self >> 24);
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
}
