#include "../decomp.h"

/* resets the object's vtable and releases the shared singleton when the last reference goes away */
GAME_FN(0x41f780, THISCALL, uint32_t, ChainMark_Destruct, (uint32_t *self)) {
    self[0] = ADDR(ChainMark_Vtable);

    ChainMark_Refs = ChainMark_Refs - 1;
    if (ChainMark_Refs == 0) {
        uint32_t obj = ChainMark_Pictures;
        if (obj != 0) {
            uint32_t *vtbl = *(uint32_t **)obj;
            CALL_THIS(vtbl[0x34 / 4], (void *)obj, 1);
            ChainMark_Pictures = 0;
        }
    }

    return CALL(ScreenObject_Destruct, self);
}
