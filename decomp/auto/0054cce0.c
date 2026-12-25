#include "../film.h"

/* the same as 54c9b0, but as a picture on any drawing surface */
GAME_FN(0x54cce0, THISCALL, void, DrawFrameOn_54cce0, (uint8_t *self, uint8_t *dst))
{
    if (!dst || !next_frame(self)) return;
    uint8_t *frame = self + 0x110;
    CALL(Surface_CopyTo32Bit, self + 0x10, frame, 0, 0, 0, 0, 0);
    struct rect part = { 0, 0, FIELD(int, self, 0x178), FIELD(int, self, 0x17c) };
    int w = FIELD(int, self, 0x180), h = FIELD(int, self, 0x184), x = 0, y = 0, size[2], *stretch = 0;
    if (self[0x188]) {
        frame_size(self, &w, &h, &x, &y);
        size[0] = w, size[1] = h, stretch = size;
    } else if (part.right > w || part.bottom > h) part.right = w, part.bottom = h;
    else if (self[0x189]) x = (w - part.right) / 2, y = (h - part.bottom) / 2;
    DRAW_PART(dst + 4, frame, FIELD(int, self, 0x120) + x, FIELD(int, self, 0x124) + y, &part, stretch);
}
