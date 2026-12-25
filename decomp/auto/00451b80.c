#include "../types/asset_list.h"
#include "../types/image_list.h"

/* constructor: sets up a duel-end effect object, loads "duel/effect/duelend.txt" with "Mege/y/", then plays a sound */
GAME_FN(0x451b80, THISCALL, uint32_t, DuelEndEffect_Construct, (uint8_t *self, uint32_t result, uint32_t start_progress)) {
    String file;
    String prefix;
    uint32_t full[4];
    uint8_t unused_alloc;
    uint32_t slot;
    Layout *layout;

    CALL(ScreenObject_Construct, self, 2);
    layout = (Layout *)(self + 0x1c);
    FIELD(uint32_t, self, 0x18) = result;
    FIELD(uint32_t, self, 0x10) = start_progress;
    FIELD(uint8_t, self, 0x14) = 1;
    slot = (uint32_t)(uintptr_t)layout;    /* the allocator the file string is built with */
    CALL(AssetList_Construct, layout);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = (uint8_t)result;
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0) = ADDR(DuelEndEffect_Vtable);
    uint32_t file_string = CALL(String_Construct, &file, STR(0x5ebd80, "duel/effect/duelend.txt"), &slot);
    uint32_t prefix_string = CALL(String_Construct, &prefix, STR(0x5eb5e0, "Mege/y/"), &unused_alloc);
    CALL(String_Concat, full, prefix_string, file_string);
    VCALL(layout, ASSETLIST_LOAD_FROM_FILE, full[0], full[1], full[2], full[3]);
    CALL(String_Tidy, &prefix, 1);
    char *text = file.text;
    if (text != 0) {
        uint8_t users = FIELD(uint8_t, text - 1, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            FIELD(uint8_t, text - 1, 0) = (uint8_t)(users - 1);
        }
    }
    if (DuelTransition_Instance != 0 && FIELD(uint8_t, DuelTransition_Instance, 4) == 0) {
        FIELD(uint8_t, DuelTransition_Instance, 5) = 1;
        FIELD(uint32_t, DuelTransition_Instance, 8) = 0;
        FIELD(uint32_t, DuelTransition_Instance, 0x10) = 0x20;
    }
    CALL(Sound_Play, (result == 0) ? 0x20000009 : 0x2000000a, 0xf);
    return (uint32_t)self;
}
