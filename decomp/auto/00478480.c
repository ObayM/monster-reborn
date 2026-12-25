#include "../decomp.h"

/* initializes a small object: sets vtable, stores a field, and sets a byte flag to 1 */
GAME_FN(0x478480, THISCALL, uint32_t, AutoArray_Construct, (void *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x0) = ADDR(AutoArray_Vtable);
    FIELD(uint32_t, self, 0x4) = value;
    FIELD(uint8_t, self, 0x8) = 1;
    return (uint32_t)self;
}
