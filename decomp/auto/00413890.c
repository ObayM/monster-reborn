#include "../types/image_list.h"

/* constructor that installs vtable ImageList_Vtable and initializes fields */
GAME_FN(0x413890, THISCALL, uint32_t, ImageList_Construct, (ImageList *self)) {
    CALL(AssetList_Construct, self);
    /* the empty allocator byte of the vector holds the high byte of the address */
    self->images.alloc = (uint8_t)((uint32_t)(uintptr_t)self >> 24);
    self->images.first = NULL;
    self->images.last = NULL;
    self->images.end = NULL;
    self->has_load_options = 0;
    self->load_option_c = 0;
    self->load_option_b = 0;
    self->load_option_a = 0;
    self->vtbl = ADDR(ImageList_Vtable);
    return (uint32_t)(uintptr_t)self;
}
