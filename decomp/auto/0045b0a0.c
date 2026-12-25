#include "../decomp.h"

/* forwards two arguments to virtual method +0xd0 of this->field_8 */
GAME_FN(0x45b0a0, THISCALL, uint32_t, Holder_CallSlotD0, (uint8_t *self, uint32_t param_2, uint32_t param_3)) {
    uint32_t inner = *(uint32_t *)(self + 8);
    uint32_t vtbl = *(uint32_t *)inner;
    uint32_t fn = *(uint32_t *)(vtbl + 0xd0);
    return CALL_THIS(fn, inner, param_2, param_3);
}
