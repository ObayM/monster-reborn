#include "../types/image_list.h"

/* decrements a global reference count and releases two cached objects when it reaches zero */
GAME_FN(0x4187f0, THISCALL, void, CardArt_DestructBase, (uint32_t *self))
{
    *self = ADDR(CardArt_Vtable);
    uint32_t count = CardArt_Users - 1;
    CardArt_Users = count;
    if (count != 0)
        return;

    Layout *list = CardArt_FullList;
    if (list) {
        VCALL(list, IMAGELIST_DELETE, 1);
        CardArt_FullList = NULL;
    }

    list = CardArt_MiniList;
    if (list) {
        VCALL(list, IMAGELIST_DELETE, 1);
        CardArt_MiniList = NULL;
    }
}
