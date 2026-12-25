#include "../types/phase_buttons.h"

/* Text_Release() taking the address as a number, which is what this function needs to compile as before */
static void Release_Path(uint32_t text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = (uint8_t)(count - 1);
    }
}

/* builds the phase buttons with the banner inside them and loads duel/phase/phase.txt */
GAME_FN(0x481040, THISCALL, PhaseButtons *, PhaseButtons_Construct, (PhaseButtons *self, uint32_t player)) {
    String file, directory, path;
    uint32_t file_allocator = player;
    uint8_t directory_allocator[4];

    CALL(ScreenObject_Construct, self, 1);
    CALL(PhaseName_Construct, &self->name);

    Layout *pictures = &self->pictures;
    CALL(AssetList_Construct, &pictures->list);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = (uint8_t)player;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    self->player = player;
    self->phase = -1;
    self->clicked = -1;
    self->base.vtbl = ADDR(PhaseButtons_Vtable);

    Phase_Buttons = (uint32_t)self;
    self->base.layer = 0xf0;

    /* the allocator byte the original never wrote, then the bytes of self */
    directory_allocator[0] = ORIG_STACK(uint8_t, 0x13);
    directory_allocator[1] = (uint8_t)(uint32_t)self;
    directory_allocator[2] = (uint8_t)((uint32_t)self >> 8);
    directory_allocator[3] = (uint8_t)((uint32_t)self >> 16);

    uint32_t file_string = CALL(String_Construct, &file, STR(0x5ec788, "duel/phase/phase.txt"), &file_allocator);
    uint32_t directory_string = CALL(String_Construct, &directory, STR(0x5eb5e0, "Mege/y/"), &directory_allocator);
    CALL(String_Concat, &path, directory_string, file_string);

    VCALL(pictures, 0, FIELD(uint32_t, &path, 0), path.text, path.length, path.room);

    Release_Path((uint32_t)directory.text);
    uint32_t file_text = (uint32_t)file.text;
    String_Reset(&directory);
    Release_Path(file_text);

    self->glow = 0x100;
    self->reveal = 0x200;
    return self;
}
