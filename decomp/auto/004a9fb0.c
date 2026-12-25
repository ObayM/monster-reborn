#include "../types/surface.h"

GAME_FN(0x4a9fb0, THISCALL, void, Surface_GetSize, (Surface *self, uint32_t *out_width, uint32_t *out_height)) {
    *out_width = self->width;
    *out_height = self->height;
}
