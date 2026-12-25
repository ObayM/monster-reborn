#include "../decomp.h"

/* constructor: sets vtable, defaults, and registers the instance in a global */
GAME_FN(0x4a6a50, THISCALL, uint32_t, DirectSound_Construct, (uint32_t *self)) {
    self[0] = ADDR(DirectSound_Vtable);
    self[1] = 0;
    self[2] = 0;
    if (CALL(Com_InitThread) != 0) {
        FIELD(uint8_t, self, 0x14) = 0;
    } else {
        FIELD(uint8_t, self, 0x14) = 1;
    }
    self[3] = 7;
    uint32_t r = CALL(DirectSound_Init, self);
    DirectSound_InitError = r;
    if (r == 0) {
        CALL(WindowHandlers_AddForCurrentThread, self);
    }
    return (uint32_t)self;
}
