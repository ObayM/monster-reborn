#include "../types/phase_buttons.h"

/* lets go of a string's text: the byte in front counts who else uses it (Text_Release, written out here) */
static void ReleaseText(uint8_t *text) {
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
}

/* phase-name banner constructor: sets up the base and the layout, then passes "Mege/y/" +
 * "duel/phase_name/phase_name.txt" to the layout's vtable[0] */
GAME_FN(0x4809a0, THISCALL, uint32_t, PhaseName_Construct, (PhaseName *self)) {
    uint8_t allocator[2] = {0, 0};
    uint32_t file[4];           /* the String "duel/phase_name/phase_name.txt" */
    uint32_t folder[4];         /* the String "Mege/y/" */
    uint32_t full[4];           /* the two joined, handed to the layout */
    Layout *pictures = &self->pictures;
    uint32_t file_text, folder_text;

    CALL(ScreenObject_Construct, self, 1);
    CALL(AssetList_Construct, &pictures->list);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = ORIG_STACK(uint8_t, 0x12);
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->phase = -1;
    self->time = 0;
    self->base.vtbl = ADDR(PhaseName_Vtable);
    self->base.layer = 0x700;
    file_text = CALL(String_Construct, file, STR(0x5ec768, "duel/phase_name/phase_name.txt"), &allocator[0]);
    folder_text = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &allocator[1]);
    CALL(String_Concat, full, folder_text, file_text);
    VCALL(pictures, 0, full[0], full[1], full[2], full[3]);

    ReleaseText((uint8_t *)folder[1]);
    folder[1] = 0;
    folder[2] = 0;
    folder[3] = 0;
    ReleaseText((uint8_t *)file[1]);
    return (uint32_t)self;
}
