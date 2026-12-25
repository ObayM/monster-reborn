#include "../decomp.h"

/* keeps the value and passes it to the object at 0x214, if there is one */
GAME_FN(0x547900, THISCALL, uint32_t, Pad_SetButtonCount, (uint8_t *self, uint32_t value))
{
    FIELD(uint32_t, self, 0x208) = value;
    uint32_t *obj = FIELD(uint32_t *, self, 0x214);
    if (!obj) return 0;
    return CALL_THIS(FIELD(uint32_t, *obj, 0x14), obj, value);
}
