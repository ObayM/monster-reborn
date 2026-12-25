#include "../decomp.h"

/* constructor: sets vtable, clears byte flags at 4..8, calls base init, returns this */
GAME_FN(0x54adc0, THISCALL, uint32_t, Mouse_Construct, (uint8_t *self)) {
    FIELD(uint32_t, self, 0) = ADDR(Mouse_Vtable);
    FIELD(uint8_t, self, 8) = 0;
    FIELD(uint8_t, self, 4) = 0;
    FIELD(uint8_t, self, 5) = 0;
    FIELD(uint8_t, self, 6) = 0;
    FIELD(uint8_t, self, 7) = 0;
    CALL(WindowHandlers_AddForCurrentThread, (uint32_t)self);
    return (uint32_t)self;
}
