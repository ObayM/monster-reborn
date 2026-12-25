#include "../decomp.h"

/* Destroys the deck card details panel and everything it owns: the scroll bar's layout,
 * the card picture surface and the base CardInfo object inside it. */
GAME_FN(0x46efb0, THISCALL, uint32_t, DeckCardInfo_Destruct, (uint8_t *self)) {
    CALL(String_Tidy, self + 0x3dc, 1);
    *(uint32_t *)(self + 0x360) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x360, 0x7fffffff);
    CALL(OwnVec_DeleteAll, self + 0x3bc);
    CALL(OwnVec_Clear, self + 0x3bc);
    CALL(AssetList_Destruct, self + 0x360);

    *(uint32_t *)(self + 0x2fc) = ADDR(Control_Vtable);
    *(uint32_t *)(self + 0x300) = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, self + 0x300);
    *(uint32_t *)(self + 0x300) = ADDR(BaseRef_Vtable);
    CALL(Surface_Destruct, self + 0x27c);

    /* lets go of the layout name at self + 0x270, written out as the destructor does it */
    {
        uint32_t text = *(uint32_t *)(self + 0x270);
        if (text != 0) {
            uint8_t *users = (uint8_t *)(text - 1);
            uint8_t count = *users;
            if (count == 0 || count == 0xff) {
                CALL(Mem_Free, users);
            } else {
                *users = (uint8_t)(count - 1);
            }
        }
    }

    *(uint32_t *)(self + 0x270) = 0;
    *(uint32_t *)(self + 0x274) = 0;
    *(uint32_t *)(self + 0x278) = 0;
    *(uint32_t *)(self + 0x1f0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x1f0, 0x7fffffff);
    CALL(OwnVec_DeleteAll, self + 0x24c);
    CALL(OwnVec_Clear, self + 0x24c);
    CALL(AssetList_Destruct, self + 0x1f0);

    *(uint32_t *)(self + 0x0) = ADDR(CardInfo_Vtable);
    *(uint32_t *)(self + 0xdc) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);
    CALL(Font_Destruct, self + 0x15c);
    CALL(Surface_Destruct, self + 0xdc);

    CALL(SharedRef_DestructTextLayout, self + 0xcc);
    *(uint32_t *)(self + 0xc8) = ADDR(TextLayoutRef_BaseVtable);

    *(uint32_t *)(self + 0xb8) = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    CALL(SharedRef_Release, self + 0xb8);
    *(uint32_t *)(self + 0xb8) = ADDR(BaseRef_Vtable);
    CALL(String_Tidy, self + 0xa8, 1);
    CALL(String_Tidy, self + 0x98, 1);

    CALL(ImageList_Destruct, self + 0x1c);
    CALL(CardArt_DestructBase, self + 0x18);
    return CALL(ScreenObject_Destruct, self);
}
