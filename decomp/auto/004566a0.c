#include "../types/image_list.h"

/* destructor: restores vtable, releases globals when the last instance goes away, then destroys base */
GAME_FN(0x4566a0, THISCALL, uint32_t, LinkEffect_Destruct, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x1c) = ADDR(CardArt_Vtable);
    CardArt_Users--;
    if (CardArt_Users == 0) {
        if (CardArt_FullList) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }
    return CALL(ScreenObject_Destruct, self);
}
