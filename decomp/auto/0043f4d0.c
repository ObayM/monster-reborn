#include "../decomp.h"

/* forwards a virtual call to the sub-object at offset 0xe8; the callee returns nothing */
GAME_FN(0x43f4d0, THISCALL, uint32_t, OkDialog_HandleInput, (uint8_t *self, uint32_t arg)) {
    uint32_t vtbl = *(uint32_t *)(self + 0xe8);
    uint32_t sub = (uint32_t)(self + 0xe8);
    return CALL_THIS(*(uint32_t *)(vtbl + 0x30), sub);
}
