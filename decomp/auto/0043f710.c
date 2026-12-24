#include "../decomp.h"

/* forwards an argument to a helper, then to a virtual method on the sub-object at +0xe8 when +0x14 is clear */
GAME_FN(0x43f710, THISCALL, void, sub_43f710_43f710, (uint8_t *self, uint32_t arg))
{
    CALL_THIS(0x488100, self, arg);
    if (FIELD(uint32_t, self, 0x14) == 0) {
        uint32_t vtbl = FIELD(uint32_t, self, 0xe8);
        CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x14), self + 0xe8, arg);
    }
}
