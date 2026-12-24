#include "../decomp.h"

/* dispatches to method +0x08 of the object stored at this+0x214, if present; returns false/zero byte when absent */
GAME_FN(0x547980, THISCALL, uint8_t, sub_547980, (uint32_t self, uint32_t param_2)) {
    uint32_t obj = *(uint32_t *)(self + 0x214);
    if (obj == 0) {
        return 0;
    }
    uint32_t vtbl = *(uint32_t *)obj;
    return (uint8_t)CALL_THIS(*(uint32_t *)(vtbl + 8), obj, param_2);
}
