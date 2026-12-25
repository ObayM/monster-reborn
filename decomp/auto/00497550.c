#include "../types/canvas.h"
#include "../pixels.h"

/* releases the GDI DC/bitmap and owned buffers, then clears the state fields */
GAME_FN(0x497550, THISCALL, void, Canvas_Release, (Canvas *self)) {
    if (self->dc != 0) {
        WIN32(DeleteDC, self->dc);
        self->dc = 0;
    }
    if (self->bitmap != 0) {
        WIN32(DeleteObject, self->bitmap);
        self->bitmap = 0;
        self->memory = 0;
    } else if (self->memory != 0) {
        CALL(Mem_Free, self->memory);
        self->memory = 0;
    }
    self->pixels = NULL;
    if (self->rows.data != 0 && self->rows.owns != 0) {
        CALL(Mem_Free, self->rows.data);
        self->rows.owns = 0;
    }
    self->rows.data = 0;
    self->loaded = 0;
    self->has_alpha = 0;
    self->ready = 0;
    self->clip_left = 0;
    self->clip_top = 0;
    self->clip_right = 0;
    self->clip_bottom = 0;
}
