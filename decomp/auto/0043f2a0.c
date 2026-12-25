#include "../decomp.h"

/* A second copy of the Dialog destructor. */
GAME_FN(0x43f2a0, THISCALL, uint32_t, Dialog_DestructCopy, (uint8_t *self)) {
    CALL(String_Tidy, self + 0xd8, 1);
    *(uint32_t *)(self + 0x5c) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x5c, 0x7fffffff);
    {
        uint32_t last = *(uint32_t *)(self + 0xc0);
        uint32_t first = *(uint32_t *)(self + 0xbc);
        CALL(OwnVec_Erase, self + 0xb8, first, last);
    }
    CALL(OwnVec_Clear, self + 0xb8);
    CALL(AssetList_Destruct, self + 0x5c);
    *(uint32_t *)(self + 0x4c) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, self + 0x4c);
    *(uint32_t *)(self + 0x4c) = ADDR(SharedRef_BaseVtable);
    *(uint32_t *)(self + 0x48) = ADDR(TextLayoutRef_BaseVtable);
    {
        uint32_t p = *(uint32_t *)(self + 0x38);
        if (p != 0) {
            uint8_t *q = (uint8_t *)(p - 1);
            uint8_t ref = *q;
            if (ref == 0 || ref == 0xff) {
                CALL(Mem_Free, q);
            } else {
                *q = (uint8_t)(ref - 1);
            }
        }
    }
    *(uint32_t *)(self + 0x38) = 0;
    *(uint32_t *)(self + 0x3c) = 0;
    *(uint32_t *)(self + 0x40) = 0;
    *(uint32_t *)(self + 0x0) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
