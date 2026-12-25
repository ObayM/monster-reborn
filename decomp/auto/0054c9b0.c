#include "../film.h"

/* copies the current frame of the film (0x178 by 0x17c) to its place on the screen: stretched into 0x180 by 0x184, keeping its shape or not, or as it is */
GAME_FN(0x54c9b0, THISCALL, void, Movie_DrawFrame, (uint8_t *self, uint8_t *dst))
{
    if (!dst || !next_frame(self)) return;
    uint32_t from = CALL(Surface_GetDirectDraw, self + 0x10);
    struct rect part = { 0, 0, FIELD(int, self, 0x178), FIELD(int, self, 0x17c) };
    int w = FIELD(int, self, 0x180), h = FIELD(int, self, 0x184), x = 0, y = 0;
    if (self[0x188]) {
        frame_size(self, &w, &h, &x, &y);
        x += FIELD(int, self, 0x120);
        y += FIELD(int, self, 0x124);
        struct rect to = { x, y, x + w, y + h };
        uint32_t surface = CALL(Surface_GetDirectDraw, dst + 0x120);
        CALL_STD(VIRTUAL(surface, 0x14), surface, &to, from, &part, 0x1000000, 0);
        return;
    }
    if (part.right > w || part.bottom > h) {
        if (part.right > w) part.right = w;
        if (part.bottom > h) part.bottom = h;
    } else if (self[0x189]) x = (w - part.right) / 2, y = (h - part.bottom) / 2;
    uint32_t surface = CALL(Surface_GetDirectDraw, dst + 0x120);
    CALL_STD(VIRTUAL(surface, 0x1c), surface, FIELD(int, self, 0x120) + x, FIELD(int, self, 0x124) + y, from, &part, 0x10);
}
