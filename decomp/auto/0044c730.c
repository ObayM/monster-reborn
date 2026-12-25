#include "../decomp.h"

static void DeckInit_helper_44c730(uint8_t *edi, uint8_t alloc_byte) {
    CALL(CardView_Construct, edi, 0);
    FIELD(uint32_t, edi, 0xb8) = 0;
    FIELD(uint32_t, edi, 0) = ADDR(Pile_Vtable);
    FIELD(uint32_t, edi, 0xc) = 0x100;
    FIELD(uint8_t, edi, 4) = 0;
    {
        uint32_t old = Pile_PictureRefs;
        Pile_PictureRefs = old + 1;
        if (old == 0) {
            uint8_t *p = (uint8_t *)CALL(Mem_Alloc, 0x8c);
            uint8_t *ecx;
            if (p != NULL) {
                CALL(ImageList_Construct, p);
                FIELD(uint8_t, p, 0x7c) = alloc_byte;
                CALL(String_Tidy, p + 0x7c, 0);
                FIELD(uint32_t, p, 0) = ADDR(Layout_Vtable);
                ecx = p;
            } else {
                ecx = NULL;
            }
            Pile_Pictures = (Layout *)((uint32_t)ecx);
            CALL(ImageList_LoadGameFile, ecx, (const char *)STR(0x5eba20, "duel/card/deck.txt"));
        }
    }
}

/* The card views of one player's side. */
GAME_FN(0x44c730, THISCALL, uint8_t *, SideViews_Construct, (uint8_t *self)) {
    uint8_t alloc_byte = ORIG_STACK(uint8_t, 0xf);
    FIELD(uint8_t, self, 0) = alloc_byte;
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    CALL(Array_ConstructEach, self + 0x10, 0x10, 0x10, AT_SharedRef_InitEmptyCardView, AT_SharedRef_DestructCardView);
    CALL(Array_ConstructEach, self + 0x110, 0x10, 5, AT_SharedRef_InitEmptyCardView, AT_SharedRef_DestructCardView);
    DeckInit_helper_44c730(self + 0x160, alloc_byte);
    DeckInit_helper_44c730(self + 0x220, alloc_byte);
    DeckInit_helper_44c730(self + 0x2e0, alloc_byte);
    CALL(BanishedPile_Construct, self + 0x3a0);
    return self;
}
