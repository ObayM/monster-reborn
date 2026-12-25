#include "../types/list_screen.h"

/* 0 the list, 1 the name box, -1 neither. */
GAME_FN(0x471160, THISCALL, int32_t, ListScreen_HitTest, (ListScreen *self)) {
    int32_t *pos = (int32_t *)((uint8_t *)guest_frame() + 0xc);
    uint32_t mouse = self->panel.mouse;
    uint32_t get_pos = FIELD(uint32_t, FIELD(uint32_t, mouse, 0), 4);
    CALL_THIS(get_pos, mouse, pos, pos + 1);

    int32_t x = pos[0];
    int32_t y = pos[1];
    int32_t left = self->left;

    if (x > (int32_t)((uint32_t)left + 0x3c) && x < (int32_t)((uint32_t)left + 0x120)) {
        int32_t top = self->top;
        if (y > (int32_t)((uint32_t)top + 0x4c) && y < (int32_t)((uint32_t)top + 0xb2))
            return 0;
    }
    if (x > (int32_t)((uint32_t)left + 0x3c) && x < (int32_t)((uint32_t)left + 0x199)) {
        int32_t top = self->top;
        if (y > (int32_t)((uint32_t)top + 0xbf) && y < (int32_t)((uint32_t)top + 0xcd))
            return 1;
    }
    return -1;
}
