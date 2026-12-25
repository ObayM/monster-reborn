#include "../decomp.h"

/* calls virtual method 0x34 if field 0x14 is set, else virtual 0x30 then helper Widget_PlaceCentered */
GAME_FN(0x488100, THISCALL, uint32_t, sub_488100, (void *self, uint32_t arg)) {
    uint32_t *vtbl = *(uint32_t **)self;
    if (FIELD(uint32_t, self, 0x14) != 0) {
        return CALL_THIS(vtbl[0x34 / 4], self, arg);
    }
    CALL_THIS(vtbl[0x30 / 4], self, arg, FIELD(uint32_t, self, 0x1c), FIELD(uint32_t, self, 0x20), 0);
    return CALL(Widget_PlaceCentered, self, arg);
}
