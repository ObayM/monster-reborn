#include "../decomp.h"

/* forwards a call to the object stored at this+4 through its vtable slot 0x3c */
GAME_FN(0x55ecf0, THISCALL, uint32_t, ForwardVTableCall_55ecf0, (void *self, uint32_t param)) {
    uint32_t obj = *(uint32_t *)((uint8_t *)self + 4);
    uint32_t vtbl;
    if (obj == 0) {
        return 1;
    }
    vtbl = *(uint32_t *)obj;
    return CALL_STD(*(uint32_t *)(vtbl + 0x3c), obj, param);
}
