#include "../decomp.h"

/* Calls Popup_UpdateFade and invokes subobject method at +0x48 if field 0x14 is zero */
GAME_FN(0x4880e0, THISCALL, void, Dialog_Update, (void *self)) {
    CALL(Popup_UpdateFade, self);
    if (FIELD(uint32_t, self, 0x14) == 0) {
        void *sub = (char *)self + 0x48;
        uint32_t *vtbl = *(uint32_t **)sub;
        CALL_THIS(vtbl[4], sub, 1);
    }
}
