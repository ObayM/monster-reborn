#include "../pictures.h"
#include "../types/screen_effect.h"

/* builds the fusion screen effect: prepares its picture layout from duel/effect/fusion.txt and stores the material cards */
GAME_FN(0x4520e0, THISCALL, uint32_t, FusionEffect_Construct,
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
            CALL(Vector_ConstructWithAlloc, (uint8_t *)(full + 0x7c), (uint32_t)alloc_full);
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
        CALL(String_AssignN, path, (uint32_t)STR(0x5eb89c, "Mege/card/list_card.txt"), length);

        uint32_t full_list = (uint32_t)CardArt_FullList;
        vtbl = *(uint32_t *)full_list;
        word0 = ((uint32_t *)path)[0];
        word1 = ((uint32_t *)path)[1];
        word2 = ((uint32_t *)path)[2];
        word3 = ((uint32_t *)path)[3];
        CALL_THIS(*(uint32_t *)vtbl, (uint8_t *)full_list, word0, word1, word2, word3);

        CALL(String_Construct, path, (uint32_t)STR(0x5eb884, "Mege/mini/list_card.txt"), (uint32_t)alloc_mini);

        uint32_t mini_list = (uint32_t)CardArt_MiniList;
        vtbl = *(uint32_t *)mini_list;
        word0 = ((uint32_t *)path)[0];
        word1 = ((uint32_t *)path)[1];
        word2 = ((uint32_t *)path)[2];
        word3 = ((uint32_t *)path)[3];
        CALL_THIS(*(uint32_t *)vtbl, (uint8_t *)mini_list, word0, word1, word2, word3);

        uint32_t picture = CALL(ImageList_Get, (uint8_t *)(uint32_t)CardArt_FullList, 0);
        uint32_t picture_vtbl = *(uint32_t *)picture;
        CALL_THIS(*(uint32_t *)(picture_vtbl + 0x38), (uint8_t *)picture,
                  (uint32_t)ADDR(CardArt_FullWidth), (uint32_t)ADDR(CardArt_FullHeight));

        picture = CALL(ImageList_Get, (uint8_t *)(uint32_t)CardArt_MiniList, 0);
        picture_vtbl = *(uint32_t *)picture;
        CALL_THIS(*(uint32_t *)(picture_vtbl + 0x38), (uint8_t *)picture,
                  (uint32_t)ADDR(CardArt_MiniWidth), (uint32_t)ADDR(CardArt_MiniHeight));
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
    uint32_t file_text = CALL(String_Construct, file, (uint32_t)STR(0x5ebd98, "duel/effect/fusion.txt"), (uint32_t)alloc_full);
    uint32_t folder_text = CALL(String_Construct, folder, (uint32_t)STR(0x5eb5e0, "Mege/y/"), (uint32_t)alloc_folder);

    CALL(String_Concat, (uint32_t)path, folder_text, file_text);

    vtbl = *(uint32_t *)pictures;
    word0 = ((uint32_t *)path)[0];
    word1 = ((uint32_t *)path)[1];
    word2 = ((uint32_t *)path)[2];
    word3 = ((uint32_t *)path)[3];
    CALL_THIS(*(uint32_t *)vtbl, pictures, word0, word1, word2, word3);

    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, file, 1);

    int32_t index = 0;
    vtbl = *(uint32_t *)pictures;
    int32_t count = (int32_t)CALL_THIS(*(uint32_t *)(vtbl + 0x24), pictures);
    if (count > 0) {
        do {
            vtbl = *(uint32_t *)pictures;
            CALL_THIS(*(uint32_t *)(vtbl + 8), pictures, (uint32_t)index, 0xffffffffu);
            index++;
            vtbl = *(uint32_t *)pictures;
            count = (int32_t)CALL_THIS(*(uint32_t *)(vtbl + 0x24), pictures);
        } while (index < count);
    }

    *(volatile uint32_t *)&self->effect.time = time;
    *(volatile uint32_t *)&self->result_card = result_card;
    *(volatile uint32_t *)&self->material_count = (material_c != 0) ? 3u : 2u;
    *(volatile uint32_t *)&self->materials[0] = material_a;
    *(volatile uint32_t *)&self->materials[1] = material_b;
    self->materials[2] = material_c;

    uint32_t transition = DuelTransition_Instance;
    if (transition != 0 && FIELD(uint8_t, transition, 0x04) == 0) {
        FIELD(uint8_t, transition, 0x05) = 1;
        transition = DuelTransition_Instance;
        FIELD(uint32_t, transition, 0x08) = 0;
        transition = DuelTransition_Instance;
        FIELD(uint32_t, transition, 0x10) = 0x20;
    }

    return (uint32_t)self;
}
