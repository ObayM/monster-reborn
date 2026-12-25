#include "../pictures.h"

/* inverts a part of the surface, whichever kind of pixels it has. 0 if it worked */
static void invert(uint8_t *surface, uint32_t part, uint16_t bits)
{
    struct rect clipped, *r = (struct rect *)CALL(Canvas_ClipRect, surface, &clipped, part);
    int pitch = FIELD(int, surface, 8), w = r->right - r->left;
    uint8_t *row = FIELD(uint8_t *, surface, 4) + r->top * pitch + r->left * 2;
    if (w < 0) w &= 7;
    for (int n = r->bottom - r->top; n > 0; n--, row += pitch)
        for (int x = 0; x < w; x++) ((uint16_t *)row)[x] ^= bits;
}
GAME_FN(0x4cc9c0, THISCALL, uint32_t, Surface_InvertRect, (uint8_t *self, uint32_t part))
{
    if (CALL(Surface_Lock, self)) return 1;
    uint8_t *surface = self + 0xc;
    switch (FIELD(uint32_t, self, 0x74)) {
    case 3: invert(surface, part, 0xffff); break;
    case 4: invert(surface, part, 0x7fff); break;
    case 5: case 6: CALL(Surface_InvertRect24, (part & 0xffffff) | ((uint32_t)(uintptr_t)surface & 0xff000000), surface, part, part); break;   /* three bytes that aren't used */
    case 7: case 8: CALL(Surface_InvertRect24In32, part, surface, part, part); break;
    case 10: case 11: CALL(Surface_InvertRect16A, part, surface, part, part); break;
    case 12: case 13: CALL(Surface_InvertRect32, part, surface, part, part); break;
    }
    CALL(Surface_Unlock, self);
    return 0;
}
