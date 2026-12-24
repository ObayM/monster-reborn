#include "../decomp.h"

/* Tests whether the current cursor position lies inside a centered rectangle. */
GAME_FN(0x43e0d0, THISCALL, uint32_t, Rect_HitTestCursor_43e0d0, (uint8_t *self))
{
    uint32_t obj = GAME_VAR(uint32_t, 0x5f33e0);
    uint32_t fn = *(uint32_t *)(*(uint32_t *)obj + 4);
    uint8_t *frame = (uint8_t *)guest_frame();

    CALL_THIS(fn, obj,
              (uint32_t *)(frame + 0x0c),
              (uint32_t *)(frame + 0x10));

    int32_t width = FIELD(int32_t, self, 0x2c);
    int32_t centerX = FIELD(int32_t, self, 0x1c);
    int32_t height = FIELD(int32_t, self, 0x30);
    int32_t centerY = FIELD(int32_t, self, 0x20);

    int32_t halfW = width / 2;
    int32_t halfH = height / 2;

    int32_t lowY = (int32_t)((uint32_t)centerY - (uint32_t)halfH);
    int32_t highY = (int32_t)((uint32_t)centerY + (uint32_t)halfH);
    int32_t lowX = (int32_t)((uint32_t)centerX - (uint32_t)halfW);
    int32_t highX = (int32_t)((uint32_t)centerX + (uint32_t)halfW);

    int32_t x = *(int32_t *)(frame + 0x0c);
    if (lowX > x)
        return (uint32_t)x & 0xffffff00u;
    if (x >= highX)
        return (uint32_t)x & 0xffffff00u;

    int32_t y = *(int32_t *)(frame + 0x10);
    if (lowY > y)
        return (uint32_t)y & 0xffffff00u;
    if (y >= highY)
        return (uint32_t)y & 0xffffff00u;

    return ((uint32_t)y & 0xffffff00u) | 1u;
}
