#include "../types/chain_mark.h"

/* resets the object's vtable and releases the shared singleton when the last reference goes away */
GAME_FN(0x41f780, THISCALL, uint32_t, ChainMark_Destruct, (ChainMark *self)) {
    self->vtbl = ADDR(ChainMark_Vtable);

    ChainMark_Refs = ChainMark_Refs - 1;
    if (ChainMark_Refs == 0) {
        ImageList *pictures = (ImageList *)ChainMark_Pictures;
        if (pictures) {
            VCALL(pictures, IMAGELIST_DELETE, 1);
            ChainMark_Pictures = 0;
        }
    }

    return CALL(ScreenObject_Destruct, (uint32_t *)self);
}
