#include "../types/image_list.h"

/* resets the vtable, drops a reference count and destroys two globals when it reaches zero */
GAME_FN(0x418840, THISCALL, uint32_t *, CardArt_DeleteBase, (uint32_t *self, uint32_t flags)) {
    self[0] = ADDR(CardArt_Vtable);

    if (--CardArt_Users == 0) {
        if (CardArt_FullList) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    if (flags & 1) {
        CALL(Mem_Free, self);
    }

    return self;
}
