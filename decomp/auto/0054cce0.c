#include "../film.h"
#include "../types/movie.h"

/* draws the movie like the normal frame drawing does, but as a picture on any drawing surface */
GAME_FN(0x54cce0, THISCALL, void, Movie_DrawFrameOn, (uint8_t *self, uint8_t *dst)) {
    if (!dst || !next_frame(self)) return;

    /* self is the Movie's own hook, the Movie itself starts one vtable word earlier */
    Movie *movie = (Movie *)(self - 4);
    uint8_t *frame = self + 0x110;
    CALL(Surface_CopyTo32Bit, &movie->frame, frame, 0, 0, 0, 0, 0);

    struct rect part = { 0, 0, movie->frame_width, movie->frame_height };
    int w = movie->width, h = movie->height;
    int x = 0, y = 0;
    int size[2];
    int *stretch = NULL;
    if (movie->stretch) {
        frame_size(self, &w, &h, &x, &y);
        size[0] = w;
        size[1] = h;
        stretch = size;
    } else if (part.right > w || part.bottom > h) {
        part.right = w;
        part.bottom = h;
    } else if (movie->center) {
        x = (w - part.right) / 2;
        y = (h - part.bottom) / 2;
    }
    DRAW_PART(dst + 4, frame, movie->x + x, movie->y + y, &part, stretch);
}
