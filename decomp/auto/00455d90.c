#include "../types/image_list.h"

/* builds the label: a screen object with its own layout of pictures, loaded from the layer font file */
GAME_FN(0x455d90, THISCALL, uint32_t, SpinLabel_Construct, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    Layout *layout = (Layout *)(self + 0x14);
    uint32_t path[4];

    CALL(ScreenObject_Construct, self, 4);
    FIELD(uint32_t, self, 0x10) = 0;
    CALL(AssetList_Construct, layout);

    uint8_t alloc = ORIG_STACK(uint8_t, 0x12);
    layout->list.images.alloc = alloc;
    layout->list.images.first = NULL;
    layout->list.images.last = NULL;
    layout->list.images.end = NULL;
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = alloc;
    String_Reset(&layout->name);
    layout->list.vtbl = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x00) = ADDR(SpinLabel_Vtable);

    uint32_t file = CALL(String_Construct, frame + 0x2c, STR(0x5ebdf8, "duel/effect/layerfont.txt"), frame + 0x12);
    uint32_t base = CALL(String_Construct, frame + 0x1c, STR(0x5eb5e0, "Mege/y/"), frame + 0x13);
    CALL(String_Concat, path, base, file);
    uint32_t load = GAME_VAR(uint32_t, ADDR(Layout_Vtable));
    CALL_THIS(load, layout, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, frame + 0x1c, 1);
    char *text = FIELD(char *, frame, 0x30);
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }

    return (uint32_t)self;
}
