#include "../decomp.h"

/* constructor: calls base init with 4, then sets vtable and fields */
GAME_FN(0x451f70, THISCALL, uint32_t *, ClickEffect_Construct, (uint32_t *self, uint32_t a, uint32_t b)) {
    CALL(ScreenObject_Construct, self, 4);
    self[5] = a;
    self[4] = 0;
    self[0] = ADDR(ClickEffect_Vtable);
    self[6] = b;
    self[3] = 0xf00;
    return self;
}
