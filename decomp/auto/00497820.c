#include "../types/canvas.h"
#include "../pixels.h"

/* constructor: sets vtables and zeroes fields */
GAME_FN(0x497820, THISCALL, void *, Canvas_Construct, (Canvas *canvas)) {
    canvas->rows.vtbl = ADDR(OwnedArray_RowsVtable);
    canvas->rows.data = 0;
    canvas->rows.owns = 0;
    canvas->ready = 0;
    canvas->unknown_48 = 0;
    canvas->locked_pixels = 0;
    canvas->unknown_4c = 0;
    canvas->vtbl = ADDR(Canvas_BaseVtable);
    canvas->memory = 0;
    canvas->pixels = 0;
    canvas->bitmap = 0;
    canvas->use_dib = 0;
    canvas->dc = 0;
    canvas->key_color = 0;
    canvas->loaded = 0;
    canvas->fill_color = 0;
    canvas->has_alpha = 0;
    canvas->clip_left = 0;
    canvas->clip_top = 0;
    canvas->clip_right = 0;
    canvas->clip_bottom = 0;
    return canvas;
}
