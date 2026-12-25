#include "../decomp.h"

/* resets the vtable, drops a reference count and destroys two globals when it reaches zero */
GAME_FN(0x418840, THISCALL, uint32_t *, CardArt_DeleteBase, (uint32_t *self, uint32_t flags)) {
    uint32_t *obj;
    uint32_t count;

    self[0] = ADDR(CardArt_Vtable);

    count = CardArt_Users - 1u;
    CardArt_Users = count;

    if (count == 0) {
        obj = (uint32_t *)(uint32_t)CardArt_FullList;
        if (obj != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x34), obj, 1);
            CardArt_FullList = (Layout *)(0);
        }

        obj = (uint32_t *)(uint32_t)CardArt_MiniList;
        if (obj != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x34), obj, 1);
            CardArt_MiniList = (Layout *)(0);
        }
    }

    if ((flags & 1u) != 0) {
        CALL(Mem_Free, self);
    }

    return self;
}
