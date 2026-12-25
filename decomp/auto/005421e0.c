#include "../decomp.h"

/* computes two virtual results, then forwards both plus the argument to a third virtual method */
GAME_FN(0x5421e0, THISCALL, uint32_t, GameFile_SaveAs, (void *self, uint32_t arg)) {
    uint32_t vtbl = *(uint32_t *)self;
    uint32_t u = CALL_THIS(*(uint32_t *)(vtbl + 0x30), self);
    uint32_t vtbl2 = *(uint32_t *)self;
    uint32_t v = CALL_THIS(*(uint32_t *)(vtbl2 + 0x2c), self);
    return CALL_THIS(*(uint32_t *)(vtbl + 4), self, arg, v, u);
}
