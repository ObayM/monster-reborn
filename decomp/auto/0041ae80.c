#include "../types/image_list.h"

/* constructor: calls base ctor, zeroes the vector and load options and the name string, sets vtable Layout_Vtable;
 * the strings' first bytes get the high byte of `this` (stack garbage in the original) */
GAME_FN(0x41ae80, THISCALL, uint32_t, Layout_Construct, (Layout *self)) {
    uint8_t hi = (uint8_t)((uint32_t)self >> 24);
    CALL(AssetList_Construct, self);
    self->list.images.alloc = hi;
    self->list.images.first = NULL;
    self->list.images.last = NULL;
    self->list.images.end = NULL;
    self->list.has_load_options = 0;
    self->list.load_option_c = 0;
    self->list.load_option_b = 0;
    self->list.load_option_a = 0;
    self->name.alloc = hi;
    self->name.text = NULL;
    self->name.length = 0;
    self->name.room = 0;
    self->list.vtbl = ADDR(Layout_Vtable);
    return (uint32_t)self;
}
