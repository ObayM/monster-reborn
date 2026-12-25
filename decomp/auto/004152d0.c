#include "../types/bust_up.h"

/* constructor: builds the screen object, loads "Mege/y/" + "bust_up/start.txt" through the layout vtable,
 * picks a random start variant 0..2, and flags the duel transition screen if one is waiting */
GAME_FN(0x4152d0, THISCALL, uint32_t, BustUpStart_Construct, (BustUpStart *self)) {
    uint8_t pad[2] = {0, 0};
    uint32_t file[4];   /* String buffers, passed around as words */
    uint32_t dir[4];
    uint32_t path[4];   /* dir + file, handed to the loader as four words */
    Layout *layout = &self->pictures;

    CALL(ScreenObject_Construct, self, 2);
    self->time = 0;
    CALL(ImageList_ConstructBase, layout);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = pad[0];
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);
    self->vtbl = ADDR(BustUpStart_BaseVtable);

    uint32_t fileStr = CALL(String_Construct, file, STR(0x5eb814, "bust_up/start.txt"), &pad[0]);
    uint32_t dirStr = CALL(String_Construct, dir, STR(0x5eb5e0, "Mege/y/"), &pad[1]);
    CALL(String_Concat, path, dirStr, fileStr);
    VCALL(layout, 0, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, dir, 1);
    CALL(String_Tidy, file, 1);

    for (uint32_t i = 0, count = VCALL(layout, 36); (int32_t)i < (int32_t)count; i++, count = VCALL(layout, 36)) {
        VCALL(layout, 8, i, 0xffffffff);
    }

    self->variant = CALL(Random_Next, ADDR(Rand_Twister)) % 3;

    if (DuelTransition_Instance != 0 && FIELD(uint8_t, DuelTransition_Instance, 4) == 0) {
        FIELD(uint8_t, DuelTransition_Instance, 5) = 1;
        FIELD(uint32_t, DuelTransition_Instance, 8) = 3;
        FIELD(uint32_t, DuelTransition_Instance, 0x10) = 0x20;
    }
    return (uint32_t)self;
}
