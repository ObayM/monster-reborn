#include "../types/asset_list.h"
#include "../types/match.h"
#include "../pictures.h"

/* constructor for the main game object; initializes embedded arrays and objects and the one-time global card lists */
GAME_FN(0x444eb0, THISCALL, uint32_t, Prize_Construct, (Prize *self)) {
    /* the std::allocator byte MSVC leaves on the stack */
    uint8_t allocator = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);

    self->leave_time = 0;
    self->running = 1;
    self->again = 0;

    CALL(Array_ConstructEach, (uint8_t *)self + 0x40, 0xdc, 3, AT_TextSprite_Init, AT_TextSprite_Destruct);
    CALL(Array_ConstructEach, &self->sparks, 0x20, 8, AT_Spark_Construct, 0x445230);
    self->card_pictures = ADDR(CardArt_Vtable);

    if (CardArt_Users++ == 0) {
        Layout *full = (Layout *)CALL(Mem_Alloc, 0x8c);
        if (full) {
            CALL(ImageList_Construct, &full->list);
            full->name.alloc = allocator;
            CALL(String_Tidy, &full->name, 0);
            full->list.vtbl = ADDR(Layout_Vtable);
        }
        CardArt_FullList = full;

        Layout *mini = (Layout *)CALL(Mem_Alloc, 0x8c);
        if (mini) {
            CALL(ImageList_Construct, &mini->list);
            CALL(Vector_ConstructWithAlloc, &mini->name, &allocator);
            mini->list.vtbl = ADDR(Layout_Vtable);
        }
        CardArt_MiniList = mini;

        const char *card_list_file = (const char *)STR(0x5eb89c, "Mege/card/list_card.txt");
        String full_list_name = {0};
        full_list_name.alloc = allocator;
        CALL(String_Tidy, &full_list_name, 0);
        CALL(String_AssignN, &full_list_name, card_list_file, __builtin_strlen(card_list_file));
        Layout *full_list = CardArt_FullList;
        VCALL(full_list, ASSETLIST_LOAD_FROM_FILE, *(uint32_t *)&full_list_name,
              full_list_name.text, full_list_name.length, full_list_name.room);

        const char *mini_list_file = (const char *)STR(0x5eb884, "Mege/mini/list_card.txt");
        String mini_list_name = {0};
        mini_list_name.alloc = allocator;
        CALL(String_Tidy, &mini_list_name, 0);
        CALL(String_AssignN, &mini_list_name, mini_list_file, __builtin_strlen(mini_list_file));
        Layout *mini_list = CardArt_MiniList;
        VCALL(mini_list, ASSETLIST_LOAD_FROM_FILE, *(uint32_t *)&mini_list_name,
              mini_list_name.text, mini_list_name.length, mini_list_name.room);

        Surface *picture = (Surface *)CALL(ImageList_Get, full_list, 0);
        VCALL(picture, SURFACE_GET_SIZE, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        Surface *mini_picture = (Surface *)CALL(ImageList_Get, mini_list, 0);
        VCALL(mini_picture, SURFACE_GET_SIZE, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    CALL(Surface_Construct, &self->title);
    CALL(Surface_Construct, &self->new_mark);

    Layout *pictures = &self->pictures;
    CALL(AssetList_Construct, &pictures->list);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_ConstructWithAlloc, &pictures->list.images, &allocator);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = allocator;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    self->vtbl = ADDR(Prize_Vtable);
    CALL(Prize_PickCards, self);
    CALL(Prize_InitCardList, self);

    return (uint32_t)self;
}
