#include "../decomp.h"

/* Calls 0x43e280 and invokes subobject method at +0x48 if field 0x14 is zero */
GAME_FN(0x4880e0, THISCALL, void, sub_4880e0, (void *self)) {
    CALL_THIS(0x43e280, self);
    if (FIELD(uint32_t, self, 0x14) == 0) {
        void *sub = (char *)self + 0x48;
        uint32_t *vtbl = *(uint32_t **)sub;
        CALL_THIS(vtbl[4], sub, 1);
    }
}
