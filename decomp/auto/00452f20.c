#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../types/screen_object.h"

/* the chain-disable display: a ScreenObject with a card word and a Layout of its own */
typedef struct DisableEffect {
    ScreenObject object;        /* 0x00 */
    uint32_t unknown_10;        /* 0x10 */
    uint16_t card_word;         /* 0x14 */
    Layout layout;              /* 0x18 */
} DisableEffect;
_Static_assert(offsetof(DisableEffect, layout) == 0x18, "DisableEffect.layout");

/* Builds the chain-disable display: a Layout whose pictures come from "Mege/y/duel/chain/disable.txt". */
GAME_FN(0x452f20, THISCALL, uint32_t, DisableEffect_Construct, (DisableEffect *self, const uint16_t *source)) {
    Layout *layout = &self->layout;
    uint32_t layout_alloc;
    String file_name;
    String folder_name;
    uint32_t full_name[4];      /* a String the concatenation fills */
    uint8_t *file_ref, *folder_ref;
    uint8_t stack_alloc;
    int32_t count, i;

    CALL(ScreenObject_Construct, &self->object, 1);

    self->unknown_10 = 0;
    self->card_word = *source;

    layout_alloc = (uint32_t)(uintptr_t)layout;
    CALL(AssetList_Construct, layout);

    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);

    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;

    layout->name.alloc = (uint8_t)layout_alloc;
    CALL(String_Tidy, &layout->name, 0);

    layout->list.vtbl = ADDR(Layout_Vtable);
    self->object.vtbl = ADDR(DisableEffect_Vtable);

    file_ref = (uint8_t *)CALL(String_Construct, &file_name, STR(0x5ebdb0, "duel/chain/disable.txt"), (uint8_t *)&layout_alloc);

    /* Keep this read at this point: it observes a byte in the original stack frame. */
    stack_alloc = ORIG_STACK(uint8_t, 0x13);
    folder_ref = (uint8_t *)CALL(String_Construct, &folder_name, STR(0x5eb5e0, "Mege/y/"), &stack_alloc);

    CALL(String_Concat, &full_name, folder_ref, file_ref);

    VCALL(layout, ASSETLIST_LOAD_FROM_FILE, full_name[0], full_name[1], full_name[2], full_name[3]);

    CALL(String_Tidy, &folder_name, 1);
    CALL(String_Tidy, &file_name, 1);

    count = (int32_t)VCALL(layout, 0x24);
    i = 0;
    while (i < count) {
        VCALL(layout, ASSETLIST_USE, i, 0xffffffffu);
        i++;
        count = (int32_t)VCALL(layout, 0x24);
    }

    self->object.layer = 0x111;
    return (uint32_t)(uintptr_t)self;
}
