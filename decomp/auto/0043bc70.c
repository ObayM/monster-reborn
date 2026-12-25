#include "../types/duel_list.h"

typedef struct {
    uint8_t unknown_00[0x10];
    int32_t pointer_x;          /* 0x10 */
    int32_t pointer_y;          /* 0x14 */
    SharedRef mouse;            /* 0x18 */
} HitTestFrame;

/* finds which part of the bar the pointer is over: -1 the up arrow, 1 the down arrow, 3 the knob */
GAME_FN(0x43bc70, THISCALL, void, ScrollBar_FindPartAtPointer, (ScrollBar *self)) {
    volatile HitTestFrame *frame = (volatile HitTestFrame *)guest_frame();

    if (self->style == 1) {
        /* ask which object is under the pointer, then that object for the pointer position */
        volatile SharedRef *hit = (volatile SharedRef *)VCALL(self, 0x24, &frame->mouse);
        void *mouse = hit->obj;
        VCALL(mouse, 4, &frame->pointer_x, &frame->pointer_y);

        /* the mouse reference the hit test filled in is taken off its ring again */
        frame->mouse.vtbl = ADDR(MouseRef_Vtable);
        uint32_t next = *(volatile uint32_t *)&frame->mouse.next;
        if (next != 0) {
            if (next == (uint32_t)&frame->mouse) {
                uint32_t obj = (uint32_t)frame->mouse.obj;
                if (obj != 0)
                    VCALL(obj, 0x24, 1);
            } else {
                ((SharedRef *)next)->prev = frame->mouse.prev;
                SharedRef *prev = frame->mouse.prev;
                prev->next = frame->mouse.next;
            }
        }

        int32_t x = frame->pointer_x - (self->control.x + self->control.origin_x);
        int32_t y = frame->pointer_y - (self->control.y + self->control.origin_y);
        self->pointed_part = 0;

        if (y >= 0 && y < self->height && x >= 0) {
            int32_t arrow = self->arrow_width;
            int32_t track = self->track_width;
            if (x < track + arrow * 2) {
                if (x < arrow)
                    self->pointed_part = -1;
                else if (x >= track + arrow)
                    self->pointed_part = 1;
            }
        }

        if (y >= 0x35 && y < 0x55) {
            int32_t knob;
            if (self->drag_mode == 3) {
                knob = self->drag_position;
            } else {
                int32_t span = self->maximum - self->minimum;
                int32_t travel = self->track_width - self->knob_width;
                knob = (travel * (self->value - self->minimum) + span / 2) / span;
            }
            int32_t arrow = self->arrow_width;
            if (x >= arrow + knob && x < self->knob_width + arrow + knob) {
                self->pointed_part = 3;
                self->drag_position = knob;
            }
        }
    } else {
        CALL(ScrollBar_SetHitRegion, self);
    }
}
