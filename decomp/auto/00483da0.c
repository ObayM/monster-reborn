#include "../types/button.h"
#include "../types/deck_table.h"
#include "../pictures.h"
#include "../types/screen.h"

/* constructs the global game state object and its many subobjects */
GAME_FN(0x483da0, THISCALL, uint32_t, DeckEdit_Construct, (uint8_t *self)) {
    uint8_t alloc_storage[2];
    Screen *screen = (Screen *)self;
    Layout *pictures = (Layout *)(self + 0x10);

    screen->unknown_08 = 0;
    screen->game = 0;
    screen->vtbl = ADDR(Screen_Vtable);
    CALL(ImageList_ConstructBase, &pictures->list);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;

    alloc_storage[0] = ORIG_STACK(uint8_t, 0x12);
    alloc_storage[1] = ORIG_STACK(uint8_t, 0x13);
    CALL(Vector_ConstructWithAlloc, (Vector *)&pictures->name, &alloc_storage[0]);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x9c) = ADDR(CardArt_Vtable);

    if (CardArt_Users++ == 0) {
        uint32_t raw = CALL(Mem_Alloc, sizeof(Layout));
        CardArt_FullList = raw ? (Layout *)CALL(Layout_Construct, (Layout *)raw) : NULL;
        raw = CALL(Mem_Alloc, sizeof(Layout));
        CardArt_MiniList = raw ? (Layout *)CALL(Layout_Construct, (Layout *)raw) : NULL;

        uint32_t text[4];   /* a std::string on the stack, passed by value to the load calls */
        *(uint8_t *)text = alloc_storage[0];
        CALL(String_Tidy, text, 0);
        const char *path = (const char *)STR(0x5eb89c, "Mege/card/list_card.txt");
        uint32_t length = 0;
        while (path[length] != 0) length++;
        CALL(String_AssignN, text, path, length);
        VCALL(CardArt_FullList, 0, text[0], text[1], text[2], text[3]);

        CALL(String_Construct, text, STR(0x5eb884, "Mege/mini/list_card.txt"), &alloc_storage[1]);
        VCALL(CardArt_MiniList, 0, text[0], text[1], text[2], text[3]);

        Surface *picture = (Surface *)CALL(ImageList_Get, CardArt_FullList, 0);
        VCALL(picture, SURFACE_GET_SIZE, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));
        picture = (Surface *)CALL(ImageList_Get, CardArt_MiniList, 0);
        VCALL(picture, SURFACE_GET_SIZE, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    CALL(DeckCardInfo_Construct, self + 0xa0);
    CALL(TrunkPanel_Construct, self + 0x48c);
    CALL(Surface_Construct, (Surface *)(self + 0x5254));
    CALL(Surface_Construct, (Surface *)(self + 0x52dc));
    CALL(DeckTable_Construct, (DeckTable *)(self + 0x536c));

    SharedRef *file_window = (SharedRef *)(self + 0x5f68);
    file_window->obj = 0;
    file_window->vtbl = ADDR(FileWindowRef_Vtable);
    file_window->prev = 0;
    file_window->next = 0;

    Button *button = (Button *)(self + 0x5f78);
    CALL(ScreenObject_Construct, button, 1);
    CALL(Layout_Construct, &button->pictures);
    CALL(SharedRef_ConstructInput, &button->input, 0, 0);
    button->offset_x = 0;
    button->offset_y = 0;
    button->draw_mode = 0;
    button->vtbl = ADDR(Button_Vtable);
    button->by_left = 1;
    button->by_right = 0;
    button->pointed_at = 0;
    button->is_default = 0;
    button->released = 0;
    button->down = 0;
    button->enabled = 1;
    button->clicked = 0;

    CALL(Button_Construct, self + 0x6040);
    CALL(Button_Construct, self + 0x6108);
    CALL(SharedRef_ConstructPanel, self + 0x61d4, 0, 0);
    CALL(Vector_Construct, self + 0x61e4);

    DialogList_Current = (uint32_t)(self + 0x61d4);
    screen->vtbl = ADDR(DeckEdit_Vtable);
    return (uint32_t)self;
}
