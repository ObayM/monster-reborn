#include "../decomp.h"

/* tears down the subobjects and resets their vtables */
GAME_FN(0x440bd0, THISCALL, uint32_t, CoinDialog_Destruct, (uint8_t *self)) {
    uint32_t v;
    uint32_t p;
    uint8_t c;
    uint8_t *esi;
    uint8_t *ebp;
    uint32_t eax_val;
    uint32_t ecx_val;

    v = *(uint32_t *)(self + 0x168);
    if (v != 0) {
        p = v - 1;
        c = *(uint8_t *)p;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p);
        } else {
            *(uint8_t *)p = (uint8_t)(c - 1);
        }
    }

    *(uint32_t *)(self + 0x168) = 0;
    *(uint32_t *)(self + 0x16c) = 0;
    *(uint32_t *)(self + 0x170) = 0;

    esi = self + 0xe8;
    *(uint32_t *)esi = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), esi, 0x7fffffff);

    eax_val = *(uint32_t *)(esi + 0x64);
    ecx_val = *(uint32_t *)(esi + 0x60);
    ebp = esi + 0x5c;
    CALL(OwnVec_Erase, ebp, ecx_val, eax_val);
    CALL(OwnVec_Clear, ebp);
    CALL(AssetList_Destruct, esi);

    esi = self + 0x5c;
    CALL(String_Tidy, esi + 0x7c, 1);
    *(uint32_t *)esi = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), esi, 0x7fffffff);

    ebp = esi + 0x5c;
    CALL(OwnVec_DeleteAll, ebp);
    CALL(OwnVec_Clear, ebp);
    CALL(AssetList_Destruct, esi);

    ebp = self + 0x48;
    esi = ebp + 4;
    *(uint32_t *)esi = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, esi);
    *(uint32_t *)esi = ADDR(BaseRef_Vtable);
    *(uint32_t *)ebp = ADDR(TextLayoutRef_BaseVtable);
    CALL(String_Tidy, self + 0x34, 1);

    *(uint32_t *)self = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
