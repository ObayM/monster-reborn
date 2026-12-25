#include "../decomp.h"

GAME_FN(0x564f60, THISCALL, void *, Thread_Init, (void *self)) {
    FIELD(uint32_t, self, 0x0) = STR(0x5dcdc8, "$<\\");
    FIELD(uint32_t, self, 0x8) = 0xffffffff;
    FIELD(uint8_t, self, 0x4) = 0;
    FIELD(uint8_t, self, 0x5) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    return self;
}
