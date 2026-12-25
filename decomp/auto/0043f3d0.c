#include "../decomp.h"

GAME_FN(0x43f3d0, THISCALL, uint32_t, Dialog_Destruct, (uint32_t self)) {
    uint32_t esi = self + 0x5c;
    uint32_t ebp;

    CALL(String_Tidy, esi + 0x7c, 1);
    *(uint32_t *)esi = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), esi, 0x7fffffff);
    ebp = esi + 0x5c;
    CALL(OwnVec_DeleteAll, ebp);
    CALL(OwnVec_Clear, ebp);
    CALL(AssetList_Destruct, esi);

    ebp = self + 0x48;
    esi = ebp + 4;
    *(uint32_t *)esi = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, esi);
    *(uint32_t *)esi = ADDR(SharedRef_BaseVtable);
    *(uint32_t *)ebp = ADDR(TextLayoutRef_BaseVtable);

    {
        uint32_t p = *(uint32_t *)(self + 0x38);
        if (p != 0) {
            uint8_t *base = (uint8_t *)(p - 1);
            uint8_t c = *base;
            if (c == 0 || c == 0xff) {
                CALL(Mem_Free, (uint32_t)base);
            } else {
                *base = (uint8_t)(c - 1);
            }
        }
    }
    *(uint32_t *)(self + 0x38) = 0;
    *(uint32_t *)(self + 0x3c) = 0;
    *(uint32_t *)(self + 0x40) = 0;
    *(uint32_t *)self = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
