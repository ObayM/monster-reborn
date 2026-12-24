#include "../decomp.h"

/* forwards one stack argument to virtual slot +0x24 on the object at self+0x08 */
GAME_FN(0x54b7e0, THISCALL, uint32_t, ForwardVirtual24_54b7e0, (uint32_t self, uint32_t arg)) {
    uint32_t obj = *(uint32_t *)(self + 0x08);
    uint32_t vtbl = *(uint32_t *)obj;
    uint32_t fn = *(uint32_t *)(vtbl + 0x24);
    return CALL_THIS(fn, obj, arg);
}
