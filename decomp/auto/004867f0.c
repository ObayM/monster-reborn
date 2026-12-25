#include "../types/duel_list.h"

/* the part of the scroll bar the pointer is on, as pointed_part: -1 and 1 the arrows, -2 and 2 around the knob, 3 the knob */
typedef struct HitLocal {
    int32_t x;          /* 0x00 */
    int32_t y;          /* 0x04 */
    uint32_t node[4];   /* 0x08  a temporary MouseRef ring node: {vtbl, object, next, prev} */
} HitLocal;

GAME_FN(0x4867f0, THISCALL, void, ScrollBar_SetHitRegion, (ScrollBar *self)) {
    HitLocal loc = {0};
    uint32_t result = VCALL(self, 0x24, loc.node);
    uint32_t object = FIELD(uint32_t, result, 4);
    VCALL(object, 4, &loc.x, &loc.y);

    loc.node[0] = ADDR(MouseRef_Vtable);
    if (loc.node[2] != 0) {
        if (loc.node[2] == (uint32_t)(uintptr_t)&loc.node[0]) {
            if (loc.node[1] != 0) {
                VCALL(loc.node[1], 0x24, 1);
            }
        } else {
            /* unlink the temporary node from the ring again */
            FIELD(uint32_t, loc.node[2], 0xc) = loc.node[3];
            FIELD(uint32_t, loc.node[3], 0x8) = loc.node[2];
        }
    }

    int32_t a = loc.x - (self->control.x + self->control.origin_x);
    int32_t b = loc.y - (self->control.y + self->control.origin_y);
    if (FIELD(uint8_t, self, 0x50) != 0) {
        int32_t t = a;
        a = b;
        b = t;
    }

    self->pointed_part = 0;
    if (a < 0 || a >= self->height || b < 0) {
        return;
    }

    int32_t arrow_width = self->arrow_width;
    int32_t track_width = self->track_width;
    if (b >= track_width + arrow_width * 2) {
        return;
    }

    int32_t knob;
    if (self->drag_mode == 3) {
        knob = self->drag_position;
    } else {
        int32_t span = self->maximum - self->minimum;
        knob = ((track_width - self->knob_width) * (self->value - self->minimum) + span / 2) / span;
    }

    if (b < arrow_width) {
        self->pointed_part = -1;
        return;
    }
    if (b >= track_width + arrow_width) {
        self->pointed_part = 1;
        return;
    }
    if (b < arrow_width + knob) {
        self->pointed_part = -2;
        return;
    }
    if (b >= self->knob_width + arrow_width + knob) {
        self->pointed_part = 2;
        return;
    }
    self->pointed_part = 3;
    self->drag_position = knob;
}
