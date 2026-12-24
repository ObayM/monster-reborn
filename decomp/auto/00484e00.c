#include "../decomp.h"

/* constructor: constructs the base subobject at +0x10 then installs this class's vtable */
GAME_FN(0x484e00, THISCALL, void, sub_484e00, (void *self)) {
    CALL_THIS(0x54b910, (uint8_t *)self + 0x10);
    FIELD(uint32_t, self, 0) = 0x5db258;
}
