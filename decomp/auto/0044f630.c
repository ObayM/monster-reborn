#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/screen_effect.h"

/* constructor of the summon effect; the first user of the card art loads the two card lists */
GAME_FN(0x44f630, THISCALL, ScreenEffect *, SummonEffect_Construct, (ScreenEffect *self, uint32_t card, CardSpot *spot)) {
    uint8_t full_alloc = 0, mini_alloc = 0;
    uint32_t list_path[4] = {0, 0, 0, 0};
    uint32_t path[4] = {0};
    uint32_t name[4] = {0};
    uint32_t folder[4] = {0};

    CALL(ScreenObject_Construct, self, 1);
    self->time = 0;
    FIELD(uint32_t, self, 0x24) = ADDR(CardArt_Vtable);
    if (CardArt_Users++ == 0) {
        Layout *full = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (full) {
            CALL(ImageList_Construct, full);
            CALL(Vector_ConstructWithAlloc, &full->name, &full_alloc);
            full->list.vtbl = ADDR(Layout_Vtable);
        } else {
            full = NULL;
        }
        CardArt_FullList = full;

        Layout *mini = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (mini) {
            CALL(ImageList_Construct, mini);
            CALL(Vector_ConstructWithAlloc, &mini->name, &mini_alloc);
            mini->list.vtbl = ADDR(Layout_Vtable);
        } else {
            mini = NULL;
        }
        CardArt_MiniList = mini;

        {
            Layout *list = CardArt_FullList;
            CALL(String_Construct, list_path, STR(0x5eb89c, "Mege/card/list_card.txt"), &mini_alloc);
            VCALL(list, ASSETLIST_LOAD_FROM_FILE, list_path[0], list_path[1], list_path[2], list_path[3]);
        }
        {
            Layout *list = CardArt_MiniList;
            CALL(String_Construct, list_path, STR(0x5eb884, "Mege/mini/list_card.txt"), &mini_alloc);
            VCALL(list, ASSETLIST_LOAD_FROM_FILE, list_path[0], list_path[1], list_path[2], list_path[3]);
        }
        {
            Layout *list = CardArt_FullList;
            uint32_t picture = CALL(ImageList_Get, list, 0);
            VCALL(picture, SURFACE_GET_SIZE, &CardArt_FullWidth, &CardArt_FullHeight);
        }
        {
            Layout *list = CardArt_MiniList;
            uint32_t picture = CALL(ImageList_Get, list, 0);
            VCALL(picture, SURFACE_GET_SIZE, &CardArt_MiniWidth, &CardArt_MiniHeight);
        }
    }

    Layout *pictures = (Layout *)((uint8_t *)self + 0x28);
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = (uint8_t)(uint32_t)spot;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    self->vtbl = ADDR(SummonEffect_Vtable);
    self->layer = 0x110;
    uint64_t position = CALL64(Place_GetScreenPos, spot->player, spot->place, spot->index);
    FIELD(uint32_t, self, 0x14) = (uint32_t)position;
    FIELD(uint32_t, self, 0x18) = (uint32_t)(position >> 32);
    FIELD(uint32_t, self, 0x20) = card;
    FIELD(uint16_t, self, 0x1c) = spot->word;

    uint32_t name_string = CALL(String_Construct, name, STR(0x5ebce0, "duel/effect/summon.txt"), &spot);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &card);
    CALL(String_Concat, path, folder_string, name_string);
    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, name, 1);
    return self;
}
