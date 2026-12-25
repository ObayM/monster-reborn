#include "../types/list_screen.h"

/* 0 the list, 1 the name box, -1 neither. */
GAME_FN(0x471160, THISCALL, int32_t, ListScreen_HitTest, (ListScreen *self)) {
    int32_t *pos = (int32_t *)((uint8_t *)guest_frame() + 0xc); /* the mouse's x and y */
    Control *mouse = (Control *)self->panel.mouse;
    VCALL(mouse, 4, pos, pos + 1);

    int32_t x = pos[0];
    int32_t y = pos[1];
    int32_t left = self->left;
    int32_t top = self->top;

    if (x > left + 0x3c && x < left + 0x120 && y > top + 0x4c && y < top + 0xb2)
        return 0;
    if (x > left + 0x3c && x < left + 0x199 && y > top + 0xbf && y < top + 0xcd)
        return 1;
    return -1;
}
