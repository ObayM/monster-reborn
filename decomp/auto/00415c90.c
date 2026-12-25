#include "../types/bust_up.h"

/* constructor for the duel result (bust-up) screen: loads the win/lose/draw bust-up script and seeds a random value */
GAME_FN(0x415c90, THISCALL, BustUpResult *, BustUpResult_Construct, (BustUpResult *self)) {
    /* empty std::allocator objects the strings are constructed with */
    uint8_t alloc_a = 0;
    uint8_t alloc_b = 0;
    uint8_t alloc_c = 0;
    Layout *pictures = &self->pictures;

    CALL(ScreenObject_Construct, self, 2);
    self->time = 0;
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_a = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_c = 0;
    CALL(Vector_ConstructWithAlloc, &pictures->name, &alloc_a);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->vtbl = ADDR(BustUpResult_BaseVtable);

    uint32_t match_result = CALL(Match_GetResult);
    const char *file_name;
    uint8_t *file_alloc;
    uint8_t *folder_alloc;
    uint32_t sound;
    if (match_result == 2) {
        file_name = (const char *)STR(0x5eb828, "bust_up/lose.txt");
        file_alloc = &alloc_c;
        folder_alloc = &alloc_b;
        sound = 0x10000059;
    } else if (match_result == 3) {
        file_name = (const char *)STR(0x5eb83c, "bust_up/draw.txt");
        file_alloc = &alloc_c;
        folder_alloc = &alloc_b;
        sound = 0x1000005c;
    } else {
        file_name = (const char *)STR(0x5eb850, "bust_up/win.txt");
        file_alloc = &alloc_b;
        folder_alloc = &alloc_c;
        sound = 0x1000005d;
    }

    String file;
    String folder;
    uint32_t combined[4];
    uint32_t file_str = CALL(String_Construct, &file, file_name, file_alloc);
    uint32_t folder_str = CALL(String_Construct, &folder, (const char *)STR(0x5eb5e0, "Mege/y/"), folder_alloc);
    CALL(String_Concat, combined, folder_str, file_str);
    VCALL(pictures, 0, combined[0], combined[1], combined[2], combined[3]);
    CALL(String_Tidy, &folder, 1);
    CALL(String_Tidy, &file, 1);
    self->sound = sound;

    for (uint32_t index = 0; (int32_t)index < (int32_t)VCALL(pictures, 0x24); index++)
        VCALL(pictures, 0x08, index, 0xffffffff);

    uint32_t rem = (uint32_t)(FIELD(int32_t, (uint32_t *)pictures->list.names, 4) % 1000);
    if (rem == 0) {
        self->random_offset = 0;
    } else {
        self->random_offset = CALL(Random_Next, ADDR(Rand_Twister)) % rem;
    }

    if (DuelTransition_Instance != 0 && FIELD(uint8_t, DuelTransition_Instance, 4) == 0) {
        FIELD(uint8_t, DuelTransition_Instance, 5) = 1;
        FIELD(uint32_t, DuelTransition_Instance, 8) = 3;
        FIELD(uint32_t, DuelTransition_Instance, 0x10) = 0x20;
    }
    return self;
}
