#include "../decomp.h"

/* initializes an object: runs base setup, then sets its vtable and default fields */
GAME_FN(0x445140, THISCALL, uint32_t, sub_445140, (uint8_t *self)) {
    CALL_THIS(0x45cf80, self, 1);
    *(uint32_t *)(self + 0x00) = 0x5daf9c;
    *(uint32_t *)(self + 0x18) = 0;
    *(uint8_t  *)(self + 0x04) = 0;
    *(uint32_t *)(self + 0x0c) = 0x701;
    return (uint32_t)self;
}
