#include "../decomp.h"

/* decrements a global reference count and releases two cached objects when it reaches zero */
GAME_FN(0x4187f0, THISCALL, void, CardArt_DestructBase, (uint32_t *self))
{
    uint32_t *obj;
    uint32_t *vtbl;

    *self = ADDR(CardArt_Vtable);
    uint32_t count = CardArt_Users - 1;
    CardArt_Users = count;
    if (count != 0)
        return;

    obj = (uint32_t *)(uint32_t)CardArt_FullList;
    if (obj != 0) {
        vtbl = (uint32_t *)*obj;
        CALL_THIS(vtbl[0x34 / 4], obj, 1);
        CardArt_FullList = (Layout *)(0);
    }

    obj = (uint32_t *)(uint32_t)CardArt_MiniList;
    if (obj != 0) {
        vtbl = (uint32_t *)*obj;
        CALL_THIS(vtbl[0x34 / 4], obj, 1);
        CardArt_MiniList = (Layout *)(0);
    }
}
