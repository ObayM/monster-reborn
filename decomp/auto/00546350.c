#include "../decomp.h"

/* Tries bitmap, OLE and plug-in in turn; nonzero if none took the file. */
GAME_FN(0x546350, THISCALL, uint32_t, Picture_Load, (uint32_t *self, uint32_t arg)) {
    uint32_t *vtbl = (uint32_t *)*self;
    if (CALL_THIS(vtbl[0x1c / 4], self, arg) == 0) {
        return 0;
    }
    vtbl = (uint32_t *)*self;
    if (CALL_THIS(vtbl[0x20 / 4], self, arg) == 0) {
        return 0;
    }
    vtbl = (uint32_t *)*self;
    return CALL_THIS(vtbl[0x24 / 4], self, arg) != 0;
}
