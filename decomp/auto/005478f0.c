#include "../decomp.h"

/* tail-forwards to virtual method vtable[1] of the object at this+0x214, if present */
GAME_FN(0x5478f0, THISCALL, void, Ptr_ForwardVirtual_5478f0, (uint8_t *self)) {
    uint8_t *obj = *(uint8_t **)(self + 0x214);
    if (obj != NULL) {
        uint32_t vtbl = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)(vtbl + 4), obj);
    }
}
