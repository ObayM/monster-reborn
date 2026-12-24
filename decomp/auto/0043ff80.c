#include "../decomp.h"

GAME_FN(0x43ff80, THISCALL, void *, sub_43ff80, (void *self)) {
    CALL_THIS(0x45cf80, self, 1);
    FIELD(uint32_t, self, 0x00) = 0x5dac44;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x18) = 0;
    FIELD(uint8_t, self, 0x19) = 0;
    FIELD(uint32_t, self, 0x0c) = 0x700;
    FIELD(uint32_t, self, 0x14) = 0x100;
    return self;
}
