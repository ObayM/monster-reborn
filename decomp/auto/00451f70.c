#include "../decomp.h"

/* constructor: calls base init with 4, then sets vtable and fields */
GAME_FN(0x451f70, THISCALL, uint32_t *, sub_451f70_451f70, (uint32_t *self, uint32_t a, uint32_t b)) {
    CALL_THIS(0x45cf80, self, 4);
    self[5] = a;
    self[4] = 0;
    self[0] = 0x5db354;
    self[6] = b;
    self[3] = 0xf00;
    return self;
}
