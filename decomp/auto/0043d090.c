#include "../types/card_pile.h"

/* constructor: the first pile created also sets up the shared pile pictures and loads their layout */
GAME_FN(0x43d090, THISCALL, uint32_t *, BanishedPile_Construct, (Pile *self)) {
    String path;
    String prefix;
    uint32_t combined[4];

    CALL(CardView_Construct, self, 0);
    self->count = 0;
    self->vtbl = ADDR(Pile_Vtable);
    self->layer = 0x100;
    self->active = 0;

    if (Pile_PictureRefs++ == 0) {
        uint8_t *empty1 = (uint8_t *)guest_frame() + 0x12;
        uint8_t *empty2 = (uint8_t *)guest_frame() + 0x13;
        uint8_t emptyByte = ORIG_STACK(uint8_t, 0x12);
        uint32_t path_text, prefix_text;

        Layout *pictures = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (pictures != NULL) {
            CALL(ImageList_ConstructBase, pictures);
            CALL(Vector_Construct, &pictures->list.images);
            pictures->list.vtbl = ADDR(ImageList_Vtable);
            pictures->list.has_load_options = 0;
            pictures->list.load_option_c = 0;
            pictures->list.load_option_b = 0;
            pictures->list.load_option_a = 0;
            pictures->name.alloc = emptyByte;
            CALL(String_Tidy, &pictures->name, 0);
            pictures->list.vtbl = ADDR(Layout_Vtable);
        }
        Pile_Pictures = pictures;

        path_text = CALL(String_Construct, &path, (const char *)STR(0x5eba20, "duel/card/deck.txt"), empty1);
        prefix_text = CALL(String_Construct, &prefix, (const char *)STR(0x5eb5e0, "Mege/y/"), empty2);
        CALL(String_Concat, combined, prefix_text, path_text);
        CALL_THIS(((uint32_t *)pictures->list.vtbl)[0], pictures, combined[0], combined[1], combined[2], combined[3]);
        CALL(String_Tidy, &prefix, 1);
        CALL(String_Tidy, &path, 1);
    }

    self->vtbl = ADDR(BanishedPile_Vtable);
    self->layer = 0xff;
    return (uint32_t *)self;
}
