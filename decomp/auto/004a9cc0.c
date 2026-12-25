#include "../pixels.h"
#include "../types/surface.h"

/* Every surface adds itself to the registry, so it can be restored after a mode change. */
GAME_FN(0x4a9cc0, THISCALL, uint32_t *, Surface_Construct, (Surface *self)) {
    uint32_t entry[4];              /* the registry maps the surface pointer to itself */
    uint8_t empty_alloc;

    entry[1] = (uint32_t)self;
    empty_alloc = ORIG_STACK(uint8_t, 0x0b);
    entry[2] = ORIG_STACK(uint32_t, 0x14);
    entry[3] = ORIG_STACK(uint32_t, 0x18);

    self->ready = 0;
    self->locked = 0;
    self->pixels = NULL;
    self->unknown_2c = 0;
    self->file_name.alloc = empty_alloc;
    self->file_name.text = NULL;
    self->file_name.length = 0;
    self->file_name.room = 0;
    self->vtbl = ADDR(Surface_Vtable);
    self->width = 0;
    self->height = 0;
    self->ddraw = 0;
    self->unknown_08 = 0;

    CALL(Surface_ResetKeyColor, self);

    self->system_memory = 1;
    self->fill_rgb = 0;
    self->fill_pixel = 0;
    self->format = PIXELS_NONE;
    self->has_alpha = 0;
    self->wants_alpha = 0;
    self->owns_pixels = 0;
    self->direct_to_screen = 0;
    self->palette_picture = 0;
    self->use_dib = 0;
    self->dib = 0;
    self->dc = 0;

    entry[0] = (uint32_t)self;
    CALL(SurfaceSet_Insert, &Surface_Registry, &entry[2], &entry[0]);

    self->keep_pixels = 0;
    return (uint32_t *)self;
}
