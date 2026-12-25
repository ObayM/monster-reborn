#include "../decomp.h"

/* initializes an object's vtable and its two embedded subobjects */
GAME_FN(0x411890, THISCALL, uint32_t, FPS_Destruct, (uint32_t *self)) {
    *self = ADDR(FPS_Vtable);
    CALL(Font_Destruct, (uint32_t *)((uint8_t *)self + 0x10));
    return CALL(GdiHook_Destruct, self);
}
