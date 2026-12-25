#include "../types/screen.h"

/* Builds the side deck screen and creates the shared full-size and miniature card lists on first use. */
GAME_FN(0x484330, THISCALL, uint32_t *, SideDeckScreen_Construct, (uint8_t *self)) {
    uint8_t alloc_layout = ORIG_STACK(uint8_t, 0x0d);
    uint8_t alloc_full = ORIG_STACK(uint8_t, 0x0e);
    uint8_t alloc_mini = ORIG_STACK(uint8_t, 0x0f);

    Screen *screen = (Screen *)self;
    screen->unknown_08 = 0;
    screen->game = 0;
    screen->vtbl = ADDR(Screen_Vtable);

    Layout *pictures = &FIELD(Layout, self, 0x10);
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = alloc_layout;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0x9c) = ADDR(CardArt_Vtable);

    uint32_t old_users = CardArt_Users;
    CardArt_Users = old_users + 1;

    if (old_users == 0) {
        union { uint32_t word[4]; String string; } path;

        uint8_t *full = (uint8_t *)(uint32_t)CALL(Mem_Alloc, sizeof(Layout));
        if (full) {
            CALL(ImageList_Construct, full);
            CALL(Vector_ConstructWithAlloc, full + 0x7c, &alloc_layout);
            FIELD(uint32_t, full, 0x00) = ADDR(Layout_Vtable);
        }
        CardArt_FullList = (Layout *)full;

        uint32_t mini = CALL(Mem_Alloc, sizeof(Layout));
        if (mini) mini = CALL(Layout_Construct, (Layout *)mini);
        CardArt_MiniList = (Layout *)mini;

        CALL(String_Construct, (uint8_t *)&path.string, STR(0x5eb89c, "Mege/card/list_card.txt"), &alloc_full);
        Layout *full_list = CardArt_FullList;
        VCALL(full_list, 0x00, path.word[0], path.word[1], path.word[2], path.word[3]);

        CALL(String_Construct, (uint8_t *)&path.string, STR(0x5eb884, "Mege/mini/list_card.txt"), &alloc_mini);
        Layout *mini_list = CardArt_MiniList;
        VCALL(mini_list, 0x00, path.word[0], path.word[1], path.word[2], path.word[3]);

        Surface *full_picture = (Surface *)(uint32_t)CALL(ImageList_Get, CardArt_FullList, 0);
        VCALL(full_picture, SURFACE_GET_SIZE, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        Surface *mini_picture = (Surface *)(uint32_t)CALL(ImageList_Get, CardArt_MiniList, 0);
        VCALL(mini_picture, SURFACE_GET_SIZE, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    CALL(DeckCardInfo_Construct, self + 0xa0);
    CALL(Surface_Construct, self + 0x48c);
    CALL(DeckTable_Construct, self + 0x518);

    SharedRef *file_window = &FIELD(SharedRef, self, 0x1114);
    file_window->obj = 0;
    file_window->vtbl = ADDR(FileWindowRef_Vtable);
    file_window->prev = 0;
    file_window->next = 0;

    CALL(SharedRef_ConstructPanel, self + 0x1124, 0, 0);
    uint8_t *panel = self + 0x1124;
    CALL(Vector_ConstructWithAlloc, panel + 0x10, &alloc_mini);
    DialogList_Current = (uint32_t)panel;

    CALL(Button_Construct, self + 0x1148);

    screen->vtbl = ADDR(SideDeckScreen_Vtable);
    return (uint32_t *)self;
}
