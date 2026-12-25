#include "../types/popup.h"

/* Tests whether the current cursor position lies inside a centered rectangle. */
GAME_FN(0x43e0d0, THISCALL, uint32_t, Popup_HitTest, (Popup *self))
{
    uint32_t mouse = (uint32_t)Mouse_Object;
    uint32_t get_position = *(uint32_t *)(*(uint32_t *)mouse + 4);
    uint8_t *frame = (uint8_t *)guest_frame();

    CALL_THIS(get_position, mouse,
              (uint32_t *)(frame + 0x0c),
              (uint32_t *)(frame + 0x10));

    int32_t width = self->width;
    int32_t centerX = self->x;
    int32_t height = self->height;
    int32_t centerY = self->y;

    int32_t halfW = width / 2;
    int32_t halfH = height / 2;

    int32_t top = (int32_t)((uint32_t)centerY - (uint32_t)halfH);
    int32_t bottom = (int32_t)((uint32_t)centerY + (uint32_t)halfH);
    int32_t left = (int32_t)((uint32_t)centerX - (uint32_t)halfW);
    int32_t right = (int32_t)((uint32_t)centerX + (uint32_t)halfW);

    int32_t x = *(int32_t *)(frame + 0x0c);
    if (left > x)
        return (uint32_t)x & 0xffffff00u;
    if (x >= right)
        return (uint32_t)x & 0xffffff00u;

    int32_t y = *(int32_t *)(frame + 0x10);
    if (top > y)
        return (uint32_t)y & 0xffffff00u;
    if (y >= bottom)
        return (uint32_t)y & 0xffffff00u;

    return ((uint32_t)y & 0xffffff00u) | 1u;
}
