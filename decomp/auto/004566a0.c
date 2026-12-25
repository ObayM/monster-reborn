#include "../decomp.h"

/* destructor: restores vtable, releases globals when the last instance goes away, then destroys base */
GAME_FN(0x4566a0, THISCALL, uint32_t, LinkEffect_Destruct, (uint32_t *self)) {
    self[0x1c / 4] = ADDR(CardArt_Vtable);
    int32_t v = GAME_VAR(int32_t, ADDR(CardArt_Users)) - 1;
    GAME_VAR(int32_t, ADDR(CardArt_Users)) = v;
    if (v == 0) {
        uint32_t obj = (uint32_t)CardArt_FullList;
        if (obj != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x34), (void *)obj, 1);
            CardArt_FullList = (Layout *)(0);
        }
        obj = (uint32_t)CardArt_MiniList;
        if (obj != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x34), (void *)obj, 1);
            CardArt_MiniList = (Layout *)(0);
        }
    }
    return CALL(ScreenObject_Destruct, self);
}
