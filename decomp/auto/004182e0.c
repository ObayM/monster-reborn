#include "../decomp.h"

/* constructor for a duel object: initialises sub-objects, lazily creates shared font/card resources, then calls CardView_SetCardId */
GAME_FN(0x4182e0, THISCALL, uint32_t, CardView_Construct, (uint8_t *self, int32_t arg)) {
    uint8_t *edi = self;
    uint8_t *esi;
    uint8_t *p;
    uint8_t *ecx;
    uint8_t tmp16;
    uint8_t tmp15;
    uint32_t old;

    CALL(ScreenObject_Construct, edi, 1);
    esi = edi + 0x54;
    CALL(CardArt_ConstructBase, esi);
    FIELD(uint32_t, esi, 0x4) = 0xffffffff;
    FIELD(uint32_t, esi, 0xc) = 0;
    FIELD(uint32_t, esi, 0x8) = ADDR(CardPictureRef_Vtable);
    FIELD(uint32_t, esi, 0x14) = 0;
    FIELD(uint32_t, esi, 0x10) = 0;
    CALL(SharedRef_InitCardPicture, esi + 0x18, 0, 0);
    CALL(SharedRef_InitCardPicture, esi + 0x28, 0, 0);
    CALL(SharedRef_InitCardPicture, esi + 0x38, 0, 0);
    CALL(SharedRef_InitCardPicture, esi + 0x48, 0, 0);

    FIELD(uint32_t, edi, 0xac) = ADDR(NumberFont_Vtable);
    old = NumberFont_Users;
    NumberFont_Users = old + 1;
    if (old == 0) {
        p = (uint8_t *)CALL(Mem_Alloc, 0x8c);
        if (p != NULL) {
            CALL(ImageList_Construct, p);
            tmp16 = ORIG_STACK(uint8_t, 0xe);
            CALL(Vector_ConstructWithAlloc, p + 0x7c, &tmp16);
            FIELD(uint32_t, p, 0) = ADDR(Layout_Vtable);
            ecx = p;
        } else {
            ecx = NULL;
        }
        NumberFont_Pictures = (Layout *)((uint32_t)ecx);
        CALL(ImageList_LoadGameFile, ecx, STR(0x5eb7d4, "duel/font/number.txt"));
    }
    FIELD(uint32_t, edi, 0xb0) = 0;
    FIELD(uint32_t, edi, 0xb4) = 10;
    FIELD(uint32_t, edi, 0) = ADDR(CardView_Vtable);

    old = CardView_Refs;
    CardView_Refs = old + 1;
    if (old == 0) {
        p = (uint8_t *)CALL(Mem_Alloc, 0x58);
        if (p != NULL) {
            CALL(CardArt_ConstructBase, p);
            FIELD(uint32_t, p, 4) = 0;
            CALL(SharedRef_InitCardPicture, p + 0x8, 0, 0);
            CALL(SharedRef_InitCardPicture, p + 0x18, 0, 0);
            CALL(SharedRef_InitCardPicture, p + 0x28, 0, 0);
            CALL(SharedRef_InitCardPicture, p + 0x38, 0, 0);
            CALL(SharedRef_InitCardPicture, p + 0x48, 0, 0);
        }
        CardView_BackPictures = (uint32_t)p;

        p = (uint8_t *)CALL(Mem_Alloc, 0x8c);
        if (p != NULL) {
            CALL(ImageList_ConstructBase, p);
            CALL(Vector_Construct, p + 0x5c);
            FIELD(uint32_t, p, 0) = ADDR(ImageList_Vtable);
            FIELD(uint8_t, p, 0x6c) = 0;
            FIELD(uint32_t, p, 0x78) = 0;
            FIELD(uint32_t, p, 0x74) = 0;
            FIELD(uint32_t, p, 0x70) = 0;
            tmp15 = ORIG_STACK(uint8_t, 0xf);
            CALL(Vector_ConstructWithAlloc, p + 0x7c, &tmp15);
            FIELD(uint32_t, p, 0) = ADDR(Layout_Vtable);
            ecx = p;
        } else {
            ecx = NULL;
        }
        CardView_Icons = (Layout *)((uint32_t)ecx);
        CALL(ImageList_LoadGameFile, ecx, STR(0x5eb870, "duel/card/card.txt"));
    }

    FIELD(uint32_t, edi, 0x30) = 0;
    FIELD(uint32_t, edi, 0x34) = 0;
    FIELD(uint8_t, edi, 0x20) = 1;
    FIELD(uint8_t, edi, 0x21) = 0;
    FIELD(uint8_t, edi, 0x22) = 0;
    FIELD(uint32_t, edi, 0x14) = 0;
    FIELD(uint32_t, edi, 0x18) = 0;
    FIELD(uint32_t, edi, 0x1c) = 0;
    FIELD(uint32_t, edi, 0x28) = 0;
    FIELD(uint32_t, edi, 0x2c) = 0;
    FIELD(uint32_t, edi, 0x40) = 0;
    FIELD(uint32_t, edi, 0x44) = 0x10000;
    FIELD(uint32_t, edi, 0x48) = 0;
    CALL(CardView_SetCardId, edi, arg);
    FIELD(uint32_t, edi, 0xc) = 0x100;
    return (uint32_t)edi;
}
