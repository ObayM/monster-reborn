#include "../decomp.h"

/* adjustor thunk: converts this to the base object and forwards the virtual call at vtable+0x44 */
GAME_FN(0x492bd0, THISCALL, uint32_t, sub_492bd0_492bd0, (uint8_t *self, uint32_t a, uint32_t b)) {
    uint32_t obj_addr = (uint32_t)(uintptr_t)self - *(uint32_t *)(self - 4) - 0x34;
    uint32_t *obj = (uint32_t *)(uintptr_t)obj_addr;
    uint32_t vtbl = *obj;
    uint32_t fn = *(uint32_t *)(vtbl + 0x44);
    return CALL_THIS(fn, obj, a, b);
}
