#include "../types/image_list.h"
#include "../types/life_display.h"

static uint32_t load_le32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* constructor: initializes the display and lazily loads the shared number font pictures */
GAME_FN(0x47c310, THISCALL, LifeDisplay *, LifeDisplay_Construct, (LifeDisplay *self)) {
    uint8_t joined[16];
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *name_alloc = frame + 0x11;
    uint8_t *file_alloc = frame + 0x12;
    uint8_t *path_alloc = frame + 0x13;
    String *path = (String *)(frame + 0x1c);        /* gets "Mege/y/" */
    String *file_name = (String *)(frame + 0x2c);   /* gets "duel/font/number.txt" */

    CALL(ScreenObject_Construct, self, 1);
    self->pictures = 0;
    self->digits.vtbl = ADDR(NumberFont_Vtable);

    uint32_t users = NumberFont_Users++;
    if (users == 0) {
        Layout *pictures = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (pictures != NULL) {
            CALL(ImageList_ConstructBase, pictures);
            CALL(Vector_Construct, &pictures->list.images);

            pictures->list.vtbl = ADDR(ImageList_Vtable);
            pictures->list.has_load_options = 0;
            pictures->list.load_option_c = 0;
            pictures->list.load_option_b = 0;
            pictures->list.load_option_a = 0;

            CALL(Vector_ConstructWithAlloc, &pictures->name, name_alloc);
            pictures->list.vtbl = ADDR(Layout_Vtable);
        }
        NumberFont_Pictures = pictures;

        uint32_t file_str = CALL(String_Construct, file_name, STR(0x5eb7d4, "duel/font/number.txt"), file_alloc);
        uint32_t path_str = CALL(String_Construct, path, STR(0x5eb5e0, "Mege/y/"), path_alloc);
        CALL(String_Concat, joined, path_str, file_str);

        CALL_THIS(*(uint32_t *)pictures->list.vtbl, pictures,
                  load_le32(joined), load_le32(joined + 4), load_le32(joined + 8), load_le32(joined + 12));

        CALL(String_Tidy, path, 1);
        CALL(String_Tidy, file_name, 1);
    }

    self->digits.glyphs = NULL;
    self->digits.columns = 10;
    self->player = 0;
    self->life = 8000;
    self->change = 0;
    self->source = -1;
    self->hold = 0;
    self->time = 0x100;
    self->count_time = 0;
    self->blink = 0;
    self->base.vtbl = ADDR(LifeDisplay_Vtable);
    self->base.layer = 0x180;
    return self;
}
