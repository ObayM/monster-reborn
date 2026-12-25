#include "../types/asset_list.h"
#include "../types/bust_up.h"

/* the duel transition screen; only the fields this touches are known */
typedef struct DuelTransition {
    uint32_t vtbl;          /* 0x00 */
    uint8_t unknown_04;     /* 0x04 */
    uint8_t unknown_05;     /* 0x05 */
    uint8_t unknown_06[2];
    uint32_t unknown_08;    /* 0x08 */
    uint32_t unknown_0c;    /* 0x0c */
    uint32_t unknown_10;    /* 0x10 */
} DuelTransition;

/* constructs the trial panel, loads its pictures and arms the duel transition */
GAME_FN(0x417a50, THISCALL, uint32_t, TrialPanel_Construct, (void *self_))
{
    TrialPanel *panel = (TrialPanel *)self_;
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t path[4];
    uint32_t *vtable;
    int32_t count;
    int32_t index;

    FIELD(uint32_t, frame, 0x14) = (uint32_t)(uintptr_t)panel;
    CALL(ScreenObject_Construct, panel, 2);

    Layout *layout = &panel->pictures;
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

    String *title = (String *)CALL(String_Construct, frame + 0x2c, STR(0x5eb860, "title/trial.txt"), frame + 0x12);
    String *folder = (String *)CALL(String_Construct, frame + 0x1c, STR(0x5eb5e0, "Mege/y/"), frame + 0x13);

    FIELD(uint32_t, frame, 0x18) = (uint32_t)(uintptr_t)path;
    CALL(String_Concat, path, folder, title);

    /* the load slot takes the file name by value, as four words */
    vtable = (uint32_t *)(uintptr_t)layout->list.vtbl;
    CALL_THIS(vtable[ASSETLIST_LOAD_FROM_FILE / 4], layout, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, frame + 0x1c, 1);
    CALL(String_Tidy, frame + 0x2c, 1);

    vtable = (uint32_t *)(uintptr_t)layout->list.vtbl;
    count = (int32_t)CALL_THIS(vtable[0x24 / 4], layout);   /* entry count */
    if (count > 0) {
        index = 0;
        do {
            vtable = (uint32_t *)(uintptr_t)layout->list.vtbl;
            CALL_THIS(vtable[ASSETLIST_USE / 4], layout, index, 0xffffffff);

            vtable = (uint32_t *)(uintptr_t)layout->list.vtbl;
            count = (int32_t)CALL_THIS(vtable[0x24 / 4], layout);
            index = index + 1;
        } while (index < count);
    }

    DuelTransition *transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
    if (transition != NULL && transition->unknown_04 == 0) {
        transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
        transition->unknown_05 = 1;
        transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
        transition->unknown_08 = 3;
        transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
        transition->unknown_10 = 0x20;
    }

    return (uint32_t)(uintptr_t)panel;
}
