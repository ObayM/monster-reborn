#include "../types/duel_list.h"

/* finds which part of the bar the pointer is over: -1 the up arrow, 1 the down arrow, 3 the knob */
GAME_FN(0x43bc70, THISCALL, void, ScrollBar_FindPartAtPointer, (ScrollBar *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t frame_addr = (uint32_t)(uintptr_t)frame;

    if (self->style != 1) {
        CALL(ScrollBar_SetHitRegion, self);
        return;
    }

    /* ask which object is under the pointer, then that object for the pointer position */
    uint32_t vtbl = self->control.vtbl;
    uint32_t hit_control = CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[9], self, frame + 0x18);
    uint32_t game = *(volatile uint32_t *)(uintptr_t)(hit_control + 4);
    uint32_t game_vtbl = *(volatile uint32_t *)(uintptr_t)game;
    CALL_THIS(((uint32_t *)(uintptr_t)game_vtbl)[1], game, frame + 0x10, frame + 0x14);

    /* the mouse reference the hit test filled in is taken off its ring again */
    *(volatile uint32_t *)(frame + 0x18) = ADDR(MouseRef_Vtable);
    uint32_t next = *(volatile uint32_t *)(frame + 0x20);
    if (next != 0) {
        if (next == frame_addr + 0x18) {
            uint32_t obj = *(volatile uint32_t *)(frame + 0x1c);
            if (obj != 0) {
                CALL_THIS(((uint32_t *)(uintptr_t)*(volatile uint32_t *)(uintptr_t)obj)[9],
                          (void *)(uintptr_t)obj, 1);
            }
        } else {
            uint32_t prev = *(volatile uint32_t *)(frame + 0x24);
            *(volatile uint32_t *)(uintptr_t)(next + 0xc) = prev;
            uint32_t prev2 = *(volatile uint32_t *)(frame + 0x24);
            uint32_t next2 = *(volatile uint32_t *)(frame + 0x20);
            *(volatile uint32_t *)(uintptr_t)(prev2 + 0x8) = next2;
        }
    }

    uint32_t off_x = *(volatile uint32_t *)(frame + 0x10)
        - (uint32_t)(self->control.x + self->control.origin_x);
    uint32_t off_y = *(volatile uint32_t *)(frame + 0x14)
        - (uint32_t)(self->control.y + self->control.origin_y);
    self->pointed_part = 0;

    if ((int32_t)off_y >= 0 && (int32_t)off_y < self->height && (int32_t)off_x >= 0) {
        uint32_t arrow = self->arrow_width;
        uint32_t track = self->track_width;
        if ((int32_t)off_x < (int32_t)(track + arrow * 2)) {
            if ((int32_t)off_x < (int32_t)arrow) {
                self->pointed_part = -1;
            } else if ((int32_t)off_x >= (int32_t)(track + arrow)) {
                self->pointed_part = 1;
            }
        }
    }

    if ((int32_t)off_y >= 0x35 && (int32_t)off_y < 0x55) {
        uint32_t knob;
        if (self->drag_mode == 3) {
            knob = self->drag_position;
        } else {
            int32_t span = self->maximum - self->minimum;
            int32_t travel = self->track_width - self->knob_width;
            int32_t position = self->value - self->minimum;
            int32_t scaled = (int32_t)((uint32_t)travel * (uint32_t)position);
            int32_t rounded = (int32_t)((uint32_t)scaled + (uint32_t)(span / 2));
            knob = (uint32_t)(rounded / span);
        }
        uint32_t arrow = self->arrow_width;
        if ((int32_t)off_x >= (int32_t)(arrow + knob)) {
            if ((int32_t)off_x < (int32_t)(self->knob_width + arrow + knob)) {
                self->pointed_part = 3;
                self->drag_position = knob;
            }
        }
    }
}
