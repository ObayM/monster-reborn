#include "../decomp.h"

/* constructs a large subobject tree and initializes its vtables and reference-counted strings */
GAME_FN(0x46efb0, THISCALL, uint32_t, DeckCardInfo_Destruct, (uint8_t *self)) {
    CALL(String_Tidy, self + 0x3dc, 1);
    *(uint32_t *)(self + 0x360) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x360, 0x7fffffff);
    CALL(OwnVec_DeleteAll, self + 0x3bc);
    CALL(OwnVec_Clear, self + 0x3bc);
    CALL(AssetList_Destruct, self + 0x360);

    *(uint32_t *)(self + 0x2fc) = ADDR(Control_Vtable);
    *(uint32_t *)(self + 0x300) = ADDR(SharedRef_MouseVtable);
    CALL(SharedRef_Unlink, self + 0x300);
    *(uint32_t *)(self + 0x300) = ADDR(SharedRef_BaseVtable);
    CALL(Surface_Destruct, self + 0x27c);

    {
        uint32_t ref = *(uint32_t *)(self + 0x270);
        if (ref != 0) {
            uint8_t *p = (uint8_t *)(ref - 1);
            uint8_t v = *p;
            if (v == 0 || v == 0xff) {
                CALL(Mem_Free, p);
            } else {
                *p = (uint8_t)(v - 1);
            }
        }
    }

    *(uint32_t *)(self + 0x270) = 0;
    *(uint32_t *)(self + 0x274) = 0;
    *(uint32_t *)(self + 0x278) = 0;
    *(uint32_t *)(self + 0x1f0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x1f0, 0x7fffffff);
    CALL(OwnVec_DeleteAll, self + 0x24c);
    CALL(OwnVec_Clear, self + 0x24c);
    CALL(AssetList_Destruct, self + 0x1f0);

    *(uint32_t *)(self + 0x0) = ADDR(CardInfo_Vtable);
    *(uint32_t *)(self + 0xdc) = 0x5da90c;
    CALL(Font_Destruct, self + 0x15c);
    CALL(Surface_Destruct, self + 0xdc);

    CALL(SharedRef_DestructTextLayout, self + 0xcc);
    *(uint32_t *)(self + 0xc8) = ADDR(TextLayoutRef_BaseVtable);

    *(uint32_t *)(self + 0xb8) = 0x5da904;
    CALL(SharedRef_Release, self + 0xb8);
    *(uint32_t *)(self + 0xb8) = ADDR(SharedRef_BaseVtable);
    CALL(String_Tidy, self + 0xa8, 1);
    CALL(String_Tidy, self + 0x98, 1);

    CALL(ImageList_Destruct, self + 0x1c);
    CALL(CardArt_DestructBase, self + 0x18);
    return CALL(ScreenObject_Destruct, self);
}
