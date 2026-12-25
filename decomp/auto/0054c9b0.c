#include "../film.h"
#include "../types/movie.h"

/* draws the film's current frame on the display's back surface: stretched to the movie's size, keeping its
 * shape or not, or clipped and centered as it is */
GAME_FN(0x54c9b0, THISCALL, void, Movie_DrawFrame, (uint8_t *self, Display *dst)) {
    if (!dst || !next_frame(self)) return;
    Movie *movie = (Movie *)(self - 4);
    uint32_t from = CALL(Surface_GetDirectDraw, &movie->frame);
    struct rect part = { 0, 0, movie->frame_width, movie->frame_height };
    int w = movie->width, h = movie->height, x = 0, y = 0;
    if (movie->stretch) {
        frame_size(self, &w, &h, &x, &y);
        x += movie->x;
        y += movie->y;
        struct rect to = { x, y, x + w, y + h };
        uint32_t surface = CALL(Surface_GetDirectDraw, &dst->back);
        CALL_STD(VIRTUAL(surface, 0x14), surface, &to, from, &part, 0x1000000, 0);
        return;
    }
    if (part.right > w || part.bottom > h) {
        if (part.right > w) part.right = w;
        if (part.bottom > h) part.bottom = h;
    } else if (movie->center) {
        x = (w - part.right) / 2;
        y = (h - part.bottom) / 2;
    }
    uint32_t surface = CALL(Surface_GetDirectDraw, &dst->back);
    CALL_STD(VIRTUAL(surface, 0x1c), surface, movie->x + x, movie->y + y, from, &part, 0x10);
}
