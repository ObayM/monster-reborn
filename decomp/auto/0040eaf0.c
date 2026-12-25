#include "../types/image_list.h"

/* remembers the load options used for pictures loaded afterwards */
GAME_FN(0x40eaf0, THISCALL, void, ImageList_SetLoadOptions, (ImageList *self, uint32_t first, uint32_t second, uint32_t third)) {
    self->load_option_a = first;
    self->has_load_options = 1;
    self->load_option_b = second;
    self->load_option_c = third;
}
