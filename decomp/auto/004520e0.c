#include "../pictures.h"
#include "../types/screen_effect.h"

/* builds the fusion effect: loads duel/effect/fusion.txt and keeps the cards involved */
GAME_FN(0x4520e0, THISCALL, FusionEffect *, FusionEffect_Construct,
    (FusionEffect *self, uint32_t time, uint32_t result_card, uint32_t material_a, uint32_t material_b,
     uint32_t material_c)) {
    uint32_t path_words[4], file_words[4], folder_words[4];
    uint8_t *path = (uint8_t *)path_words;
    uint8_t *folder = (uint8_t *)folder_words;
    uint8_t *file = (uint8_t *)file_words;
    uint32_t vtbl, word0, word1, word2, word3;
    uint8_t allocs[3];
    uint8_t *alloc_full = &allocs[0];
    uint8_t *alloc_mini = &allocs[1];
    uint8_t *alloc_folder = &allocs[2];

    CALL(ScreenObject_Construct, self, 2);

    self->frame = 0;
    self->title_angle = 0;
    FIELD(uint32_t, self, 0x34) = ADDR(CardArt_Vtable);

    uint32_t users = CardArt_Users;
    CardArt_Users = users + 1;

    if (users == 0) {
        uint32_t full = CALL(Mem_Alloc, 0x8c);
        if (full != 0) {
            CALL(ImageList_Construct, (uint8_t *)full);
            CALL(Vector_ConstructWithAlloc, (uint8_t *)(full + 0x7c), alloc_full);
            *(uint32_t *)full = ADDR(Layout_Vtable);
        } else {
            full = 0;
        }
        CardArt_FullList = (Layout *)full;

        uint32_t mini_raw = CALL(Mem_Alloc, 0x8c);
        uint32_t mini;
        if (mini_raw != 0) {
            mini = CALL(Layout_Construct, (uint8_t *)mini_raw);
        } else {
            mini = 0;
        }
        CardArt_MiniList = (Layout *)mini;

        path[0] = (uint8_t)time;
        CALL(String_Tidy, path, 0);

        uint32_t length = 0;
        while (((const uint8_t *)STR(0x5eb89c, "Mege/card/list_card.txt"))[length] != 0) {
            length++;
        }
        CALL(String_AssignN, path, STR(0x5eb89c, "Mege/card/list_card.txt"), length);

        Layout *list = CardArt_FullList;
        vtbl = list->list.vtbl;
        CALL_THIS(FIELD(uint32_t, vtbl, 0), list, path_words[0], path_words[1], path_words[2], path_words[3]);

        CALL(String_Construct, path, STR(0x5eb884, "Mege/mini/list_card.txt"), alloc_mini);
        list = CardArt_MiniList;
        vtbl = list->list.vtbl;
        CALL_THIS(FIELD(uint32_t, vtbl, 0), list, path_words[0], path_words[1], path_words[2], path_words[3]);

        uint32_t picture = CALL(ImageList_Get, CardArt_FullList, 0);
        vtbl = *(uint32_t *)picture;
        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_SIZE), picture, &CardArt_FullWidth, &CardArt_FullHeight);
        picture = CALL(ImageList_Get, CardArt_MiniList, 0);
        vtbl = *(uint32_t *)picture;
        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_SIZE), picture, &CardArt_MiniWidth, &CardArt_MiniHeight);
    }

    Layout *pictures = &self->pictures;
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    CALL(Vector_ConstructWithAlloc, &pictures->name, alloc_mini);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    self->effect.vtbl = ADDR(FusionEffect_Vtable);
    uint32_t name_string = CALL(String_Construct, file, STR(0x5ebd98, "duel/effect/fusion.txt"), alloc_full);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), alloc_folder);

    CALL(String_Concat, path, folder_string, name_string);

    vtbl = *(uint32_t *)pictures;
    CALL_THIS(*(uint32_t *)vtbl, pictures, path_words[0], path_words[1], path_words[2], path_words[3]);

    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, file, 1);

    int32_t index = 0;
    vtbl = *(uint32_t *)pictures;
    int32_t count = CALL_THIS(FIELD(uint32_t, vtbl, 0x24), pictures);
    if (count > 0) {
        do {
            vtbl = *(uint32_t *)pictures;
            CALL_THIS(FIELD(uint32_t, vtbl, 8), pictures, index, -1);
            index++;
            vtbl = *(uint32_t *)pictures;
            count = CALL_THIS(FIELD(uint32_t, vtbl, 0x24), pictures);
        } while (index < count);
    }

    self->effect.time = time;
    self->result_card = result_card;
    self->material_count = material_c ? 3 : 2;
    self->materials[0] = material_a;
    self->materials[1] = material_b;
    self->materials[2] = material_c;

    if (DuelTransition_Instance && !FIELD(uint8_t, DuelTransition_Instance, 4)) {
        FIELD(uint8_t, DuelTransition_Instance, 5) = 1;
        FIELD(uint32_t, DuelTransition_Instance, 8) = 0;
        FIELD(uint32_t, DuelTransition_Instance, 0x10) = 0x20;
    }

    return self;
}
