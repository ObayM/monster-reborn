#include "../types/card_view.h"

/* builds one of the three counted piles and makes sure their shared layout is loaded */
static void ConstructDeckPile(Pile *pile, uint8_t alloc_byte) {
    CALL(CardView_Construct, pile, 0);
    pile->count = 0;
    pile->vtbl = ADDR(Pile_Vtable);
    pile->layer = 0x100;
    pile->active = 0;
    if (Pile_PictureRefs++ == 0) {
        Layout *pictures = (Layout *)CALL(Mem_Alloc, 0x8c);
        if (pictures != NULL) {
            CALL(ImageList_Construct, pictures);
            pictures->name.alloc = alloc_byte;
            CALL(String_Tidy, &pictures->name, 0);
            pictures->list.vtbl = ADDR(Layout_Vtable);
        }
        Pile_Pictures = pictures;
        CALL(ImageList_LoadGameFile, pictures, STR(0x5eba20, "duel/card/deck.txt"));
    }
}

/* The card views of one player's side. */
GAME_FN(0x44c730, THISCALL, uint8_t *, SideViews_Construct, (SideViews *side)) {
    /* the allocator byte is the high byte of the object's own address */
    uint8_t alloc_byte = ORIG_STACK(uint8_t, 0xf);
    side->hand.alloc = alloc_byte;
    side->hand.first = NULL;
    side->hand.last = NULL;
    side->hand.end = NULL;
    CALL(Array_ConstructEach, side->table, 0x10, 16, AT_SharedRef_InitEmptyCardView, AT_SharedRef_DestructCardView);
    CALL(Array_ConstructEach, side->table + 16, 0x10, 5, AT_SharedRef_InitEmptyCardView, AT_SharedRef_DestructCardView);
    ConstructDeckPile(&side->deck, alloc_byte);
    ConstructDeckPile(&side->fusion, alloc_byte);
    ConstructDeckPile(&side->grave, alloc_byte);
    CALL(BanishedPile_Construct, &side->banished);
    return (uint8_t *)side;
}
