#include "../decomp.h"

/* asks the accessor at self+0x20 for a handler; if the handler accepts, forwards self[0x0c] */
GAME_FN(0x4a8d50, THISCALL, uint32_t, sub_4a8d50, (uint8_t *self))
{
    uint32_t obj;
    uint32_t tbl;
    uint32_t fn;
    uint8_t flag;

    obj = CALL_THIS(0x4ac0f0, (uint32_t)(self + 0x20));
    if (obj == 0) {
        return 0;
    }
    tbl = FIELD(uint32_t, (void *)obj, 0);
    fn = FIELD(uint32_t, (void *)tbl, 0x60);
    if (CALL_THIS(fn, tbl, obj) == 0) {
        return 0;
    }
    flag = FIELD(uint8_t, self, 0xc);
    return CALL_THIS(0x4a8c70, (uint32_t)self, (uint32_t)flag);
}
