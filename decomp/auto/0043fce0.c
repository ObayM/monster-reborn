#include "../decomp.h"

/* forwards an argument to this object and, when a flag is clear, to two embedded subobjects */
GAME_FN(0x43fce0, THISCALL, uint32_t, sub_43fce0_43fce0, (void *self, uint32_t arg))
{
    uint32_t result;

    CALL_THIS(0x488100u, self, arg);

    if (FIELD(uint32_t, self, 0x14) == 0) {
        uint32_t vtable = FIELD(uint32_t, self, 0xe8);
        CALL_THIS(FIELD(uint32_t, (void *)vtable, 0x14), (uint8_t *)self + 0xe8, arg);

        vtable = FIELD(uint32_t, self, 0x120);
        result = CALL_THIS(FIELD(uint32_t, (void *)vtable, 0x14), (uint8_t *)self + 0x120, arg);
    } else {
        result = FIELD(uint32_t, self, 0x14);
    }

    return result;
}
