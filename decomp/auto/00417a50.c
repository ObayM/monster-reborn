#include "../types/asset_list.h"
#include "../types/bust_up.h"

/* constructs the main object and its embedded container, then initializes a global mode */
GAME_FN(0x417a50, THISCALL, uint32_t, TrialPanel_Construct, (void *self_))
{
    uint32_t path_buf[4];
    TrialPanel *panel = (TrialPanel *)self_;
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *path = (uint8_t *)path_buf;
    Layout *layout;
    uint8_t *title;
    uint8_t *folder;
    uint8_t *vt;
    uint32_t fn;
    uint32_t word0, word1, word2, word3;
    int32_t count;
    int32_t index;
    uint8_t *transition;

    FIELD(uint32_t, frame, 0x14) = (uint32_t)(uintptr_t)panel;
    CALL(ScreenObject_Construct, panel, 2);

    layout = &panel->pictures;
    panel->time = 0;
    FIELD(uint32_t, frame, 0x18) = (uint32_t)(uintptr_t)layout;

    CALL(AssetList_Construct, layout);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;

    layout->name.alloc = FIELD(uint8_t, frame, 0x12);
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);

    panel->vtbl = ADDR(TrialPanel_Vtable);
    title = (uint8_t *)CALL(String_Construct, frame + 0x2c, (const char *)STR(0x5eb860, "title/trial.txt"), frame + 0x12);
    folder = (uint8_t *)CALL(String_Construct, frame + 0x1c, (const char *)STR(0x5eb5e0, "Mege/y/"), frame + 0x13);

    FIELD(uint32_t, frame, 0x18) = (uint32_t)(uintptr_t)path;
    CALL(String_Concat, path, folder, title);

    vt = (uint8_t *)FIELD(uint32_t, layout, 0);
    fn = FIELD(uint32_t, vt, 0);
    word0 = FIELD(uint32_t, path, 0);
    word1 = FIELD(uint32_t, path, 4);
    word2 = FIELD(uint32_t, path, 8);
    word3 = FIELD(uint32_t, path, 12);
    CALL_THIS(fn, layout, word0, word1, word2, word3);

    CALL(String_Tidy, frame + 0x1c, 1);
    CALL(String_Tidy, frame + 0x2c, 1);

    vt = (uint8_t *)FIELD(uint32_t, layout, 0);
    fn = FIELD(uint32_t, vt, 0x24);
    count = (int32_t)CALL_THIS(fn, layout);
    if (count > 0) {
        index = 0;
        do {
            vt = (uint8_t *)FIELD(uint32_t, layout, 0);
            fn = FIELD(uint32_t, vt, ASSETLIST_USE);
            CALL_THIS(fn, layout, index, 0xffffffff);

            vt = (uint8_t *)FIELD(uint32_t, layout, 0);
            fn = FIELD(uint32_t, vt, 0x24);
            index = index + 1;
            count = (int32_t)CALL_THIS(fn, layout);
        } while (index < count);
    }

    transition = (uint8_t *)(uintptr_t)DuelTransition_Instance;
    if (transition != 0 && FIELD(uint8_t, transition, 4) == 0) {
        FIELD(uint8_t, transition, 5) = 1;
        transition = (uint8_t *)(uintptr_t)DuelTransition_Instance;
        FIELD(uint32_t, transition, 0x08) = 3;
        transition = (uint8_t *)(uintptr_t)DuelTransition_Instance;
        FIELD(uint32_t, transition, 0x10) = 0x20;
    }

    return (uint32_t)(uintptr_t)panel;
}
