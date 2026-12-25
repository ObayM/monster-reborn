#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../types/screen_object.h"

/* Constructs the shuffle effect and loads its layout file */
GAME_FN(0x4532c0, THISCALL, uint8_t *, ShuffleEffect_Construct, (uint8_t *self, uint32_t arg)) {
    CALL(ScreenObject_Construct, self, 1u);
    FIELD(uint32_t, self, 0x10) = arg;
    FIELD(uint32_t, self, 0x14) = 0;

    Layout *layout = (Layout *)(self + 0x18);
    uint32_t alloc_slot = (uint32_t)(uintptr_t)layout;

    CALL(AssetList_Construct, layout);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);

    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;

    layout->name.alloc = (uint8_t)alloc_slot;
    CALL(String_Tidy, &layout->name, 0u);

    layout->list.vtbl = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x00) = ADDR(ShuffleEffect_Vtable);

    String shuffle;
    String prefix;
    String full;
    uint32_t shuffle_ref = CALL(String_Construct, (uint8_t *)&shuffle,
                                STR(0x5ebdc8, "duel/effect/shuffle.txt"), (uint8_t *)&alloc_slot);
    uint8_t empty_alloc = ORIG_STACK(uint8_t, 0x13);
    uint32_t prefix_ref = CALL(String_Construct, (uint8_t *)&prefix, STR(0x5eb5e0, "Mege/y/"), &empty_alloc);
    CALL(String_Concat, (uint8_t *)&full, prefix_ref, shuffle_ref);

    uint32_t *full_words = (uint32_t *)&full;
    VCALL(layout, ASSETLIST_LOAD_FROM_FILE, full_words[0], full_words[1], full_words[2], full_words[3]);

    CALL(String_Tidy, &prefix, 1u);
    CALL(String_Tidy, &shuffle, 1u);

    int32_t count = (int32_t)VCALL(layout, 0x24);
    int32_t i = 0;
    while (i < count) {
        VCALL(layout, ASSETLIST_USE, (uint32_t)i, 0xffffffffu);
        i++;
        count = (int32_t)VCALL(layout, 0x24);
    }

    ((ScreenObject *)self)->layer = 0x700;
    return self;
}
