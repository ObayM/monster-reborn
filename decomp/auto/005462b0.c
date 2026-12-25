#include "../types/picture.h"

GAME_FN(0x5462b0, THISCALL, uint32_t, Picture_Construct, (Picture *self)) {
    self->vtbl = ADDR(Picture_Vtable);
    self->bmp_info = 0;
    self->bmp = 0;
    self->bmp_bits = 0;
    self->ole = 0;
    self->module = 0;
    self->bits_handle = 0;
    self->info_handle = 0;
    return (uint32_t)self;
}
