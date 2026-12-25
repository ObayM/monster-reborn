#include "../types/canvas.h"

/* writes the size to out params, or zeros if there are no pixels */
GAME_FN(0x4977d0, THISCALL, void, Canvas_GetSize, (Canvas *canvas, uint32_t *out_width, uint32_t *out_height)) {
    if (canvas->pixels == 0) {
        *out_height = 0;
        *out_width = 0;
        return;
    }
    *out_width = (uint32_t)canvas->clip_right;
    *out_height = (uint32_t)canvas->clip_bottom;
}
