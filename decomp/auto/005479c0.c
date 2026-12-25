#include "../decomp.h"

/* Forwards to a virtual method on the object stored at this+0x214, or returns 0 if absent */
GAME_FN(0x5479c0, THISCALL, uint32_t, Pad_GetButtons, (uint8_t *self)) {
    uint8_t *obj = *(uint8_t **)(self + 0x214);
    uint8_t *vtbl;
    uint32_t fn;

    if (obj == 0) {
        return 0;
    }
    vtbl = *(uint8_t **)obj;
    fn = *(uint32_t *)(vtbl + 0x10);
    return CALL_THIS(fn, obj);
}
