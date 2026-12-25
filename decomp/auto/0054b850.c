#include "../decomp.h"

/* forwards the two arguments to the virtual method at vtable offset 0x44 of the object at [this+8], returning its result */
GAME_FN(0x54b850, THISCALL, uint32_t, MovieRef_SetPosition, (uint8_t *self, uint32_t arg1, uint32_t arg2)) {
    uint8_t *inner = *(uint8_t **)(self + 8);
    uint32_t vtbl = *(uint32_t *)inner;
    return CALL_THIS(*(uint32_t *)(vtbl + 0x44), inner, arg1, arg2);
}
