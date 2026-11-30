#include "../decomp.h"

/* if byte at 0x28 is set, clears it and calls method at vtable offset 0x80 on object from 0x4ac0f0 */
GAME_FN(0x4ac2b0, THISCALL, uint32_t, sub_4ac2b0, (void *self)) {
    if (FIELD(uint8_t, self, 0x28)) {
        FIELD(uint8_t, self, 0x28) = 0;
        void *obj = (void *)CALL_THIS(0x4ac0f0, self);
        uint32_t *vtbl = *(uint32_t **)obj;
        CALL_STD(vtbl[32], obj, 0);
    }
    return 0;
}
