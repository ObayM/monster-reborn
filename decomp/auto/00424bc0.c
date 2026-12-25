#include "../decomp.h"

typedef struct Rect4 {
    uint32_t left;   /* 0x00 */
    uint32_t top;    /* 0x04 */
    uint32_t right;  /* 0x08 */
    uint32_t bottom; /* 0x0c */
} Rect4;
_Static_assert(offsetof(Rect4, left) == 0 && offsetof(Rect4, top) == 4 &&
               offsetof(Rect4, right) == 8 && offsetof(Rect4, bottom) == 0xc, "Rect4");

/* divide by 256 toward zero, the way the original's integer math does it */
static uint32_t Div256Trunc(uint32_t x)
{
    if (x & 0x80000000u) x += 0xffu;
    return (x >> 8) | ((x & 0x80000000u) ? 0xff000000u : 0u);
}

/* divide by 2 toward zero */
static uint32_t Div2Trunc(uint32_t x)
{
    if (x & 0x80000000u) x += 1u;
    return (x >> 1) | ((x & 0x80000000u) ? 0x80000000u : 0u);
}

/* Draws a rectangle scaled around the screen center. */
GAME_FN(0x424bc0, CDECLCALL, uint32_t, Transition_DrawScaled,
        (uint32_t *self, uint32_t src, int32_t x, int32_t y, int32_t w, int32_t h, int32_t t))
{
    uint32_t center_x = ((uint32_t)x - 400u) * (uint32_t)t + 0x19000u;
    uint32_t center_y = ((uint32_t)y - 300u) * (uint32_t)t + 0x12c00u;
    uint32_t scaled_w = ((uint32_t)w - 400u) * (uint32_t)t;
    uint32_t scaled_h = ((uint32_t)h - 300u) * (uint32_t)t;

    uint32_t mid_x = Div256Trunc(center_x);
    uint32_t mid_y = Div256Trunc(center_y);
    uint32_t half_w = Div2Trunc(Div256Trunc(scaled_w + scaled_w + 0x32000u));
    uint32_t half_h = Div2Trunc(Div256Trunc(scaled_h + scaled_h + 0x25800u));

    Rect4 rect;
    rect.left = mid_x - half_w;
    rect.top = mid_y - half_h;
    rect.right = mid_x + half_w;
    rect.bottom = mid_y + half_h;

    uint32_t vtable = *self;
    CALL_THIS(((uint32_t *)vtable)[3], self, src, 0, 0, 0, 0, &rect);
    return 0;
}
