/* The film player (the opening) */
#pragma once
#include "pictures.h"

/* has the next frame drawn on the film's own surface; false if there's nothing to show. At the end it tells the player */
static inline int next_frame(uint8_t *self)
{
    if (!self[0x190] || !self[0x11c]) return 0;
    uint32_t sample = FIELD(uint32_t, self, 0x1b4);
    if (CALL_STD(VIRTUAL(sample, 0x18), sample, 0, 0, 0, 0) != 0x40003) return 1;
    CALL_THIS(VIRTUAL(self - 4, 0x14), self - 4);
    return 0;
}

/* the size to stretch to inside w by h: the film's shape is kept if 0x12a, and it's put in the middle if 0x189 */
static inline void frame_size(uint8_t *self, int *w, int *h, int *x, int *y)
{
    int all_w = *w, all_h = *h, film_w = FIELD(int, self, 0x178), film_h = FIELD(int, self, 0x17c);
    if (self[0x12a]) {
        long double wide = (long double)film_w / film_h * all_h;
        if (wide > all_w) *h = film_h * all_w / film_w; else *w = (int)(int64_t)wide;
    }
    if (self[0x189]) *x = (all_w - *w) / 2, *y = (all_h - *h) / 2;
}
