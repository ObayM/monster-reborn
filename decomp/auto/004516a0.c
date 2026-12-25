#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../types/screen_object.h"

/* constructor: builds the Layout sub-object at +0x14, resets the shared transition, and loads duel/effect/duelstart.txt through it */
GAME_FN(0x4516a0, THISCALL, uint32_t, DuelStartEffect_Construct, (uint8_t *self)) {
    Layout *layout = (Layout *)(self + 0x14);
    uint8_t alloc_file = 0;
    uint8_t alloc_prefix = 0;
    uint32_t joined[4];   /* the joined String, passed by value */
    uint32_t strings[8];  /* strings[4..7] the file name, strings[0..3] the folder prefix */
    uint32_t file;
    uint32_t prefix;
    uint8_t *transition;
    uint8_t *text;
    uint8_t users;

    CALL(ScreenObject_Construct, self, 2);
    FIELD(uint32_t, self, 0x10) = 0;

    CALL(AssetList_Construct, layout);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = 0;
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);
    ((ScreenObject *)self)->vtbl = ADDR(DuelStartEffect_Vtable);

    transition = (uint8_t *)DuelTransition_Instance;
    if (transition != 0 && transition[4] == 0) {
        transition[5] = 1;
        FIELD(uint32_t, (uint8_t *)DuelTransition_Instance, 8) = 0;
        FIELD(uint32_t, (uint8_t *)DuelTransition_Instance, 0x10) = 0x20;
    }

    file = CALL(String_Construct, &strings[4], (const char *)STR(0x5ebd64, "duel/effect/duelstart.txt"), &alloc_file);
    prefix = CALL(String_Construct, &strings[0], (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc_prefix);
    CALL(String_Concat, joined, prefix, file);

    VCALL(layout, ASSETLIST_LOAD_FROM_FILE, joined[0], joined[1], joined[2], joined[3]);

    text = (uint8_t *)strings[1];
    if (text != 0) {
        users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
    strings[1] = 0;
    strings[2] = 0;
    strings[3] = 0;

    text = (uint8_t *)strings[5];
    if (text != 0) {
        users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
    return (uint32_t)self;
}
