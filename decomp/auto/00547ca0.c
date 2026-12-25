#include "../decomp.h"

/* stores a caller-supplied value at offset 0x210 and invokes virtual method 1 on this object */
GAME_FN(0x547CA0, THISCALL, uint32_t, Joystick_SetButtonCount, (void *self, uint32_t value)) {
    void **vtbl = *(void ***)self;
    FIELD(uint32_t, (uint8_t *)self, 0x210) = value;
    CALL_THIS(vtbl[1], self);
    return 0;
}
