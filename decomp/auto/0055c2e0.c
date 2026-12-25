#include "../decomp.h"

/* constructor: sets vtable, initializes fields via SetFields, clears two flag bytes, then calls an init helper */
GAME_FN(0x55c2e0, THISCALL, uint32_t, Slide_Construct, (uint32_t *self)) {
    *self = STR(0x5dc8e8, "`uT");
    CALL(Slide_SetRange, self, 0, 0x7fffffff, 1);
    FIELD(uint8_t, self, 0x1c) = 0;
    FIELD(uint8_t, self, 0x1a) = 0;
    CALL(Slide_Reset, self);
    return (uint32_t)self;
}
