#include "../types/pad.h"

/* Reads the DirectInput device state into the current half of the pad's buttons,
   acquiring the device first when needed. */
static void Clear_Buttons(DirectPad *self)
{
    volatile uint32_t *down = (volatile uint32_t *)&self->buttons.down[self->buttons.current][0];
    for (int i = 0; i < 0x40; i++) {
        down[i] = 0;
    }
}

GAME_FN(0x548950, THISCALL, uint32_t, DirectPad_Poll, (DirectPad *self)) {
    uint8_t *buf = (uint8_t *)guest_frame() + 0x8;

    if (self->ready == 0) {
        CALL(DirectPad_Open, self);
        if (self->ready == 0) return 1;
    }

    self->buttons.current = 1 - self->buttons.current;

    if (self->has_state == 0) {
        Clear_Buttons(self);
        self->has_state = 0;
        return 1;
    }

    for (;;) {
        uint32_t device = self->input;
        uint32_t *vtbl = *(uint32_t **)(uintptr_t)device;
        CALL_STD(vtbl[0x19], device);

        device = self->input;
        vtbl = *(uint32_t **)(uintptr_t)device;
        uint32_t hr = CALL_STD(vtbl[9], device, 0x50, buf);

        if (hr == 0x8007001e) {         /* DIERR_NOTACQUIRED */
            device = self->input;
            vtbl = *(uint32_t **)(uintptr_t)device;
            uint32_t acquired = CALL_STD(vtbl[7], device);
            if (acquired != 0) {
                self->has_state = 0;
                Clear_Buttons(self);
                return 1;
            }
            if (self->has_state != 0) continue;
            break;
        }
        if (hr != 0) {
            Clear_Buttons(self);
            self->has_state = 0;
            return 1;
        }
        break;
    }

    int32_t axis = FIELD(int32_t, buf, 4);
    uint8_t *slot = (uint8_t *)self + (self->buttons.current << 8);
    slot[8] = axis < self->up_below;

    axis = FIELD(int32_t, buf, 4);
    slot = (uint8_t *)self + (self->buttons.current << 8);
    slot[9] = axis > self->down_above;

    axis = FIELD(int32_t, buf, 0);
    slot = (uint8_t *)self + (self->buttons.current << 8);
    slot[10] = axis < self->left_below;

    axis = FIELD(int32_t, buf, 0);
    slot = (uint8_t *)self + (self->buttons.current << 8);
    slot[11] = axis > self->right_above;

    if ((int32_t)self->button_count > 0) {
        int32_t i = 0;
        do {
            uint8_t pressed = buf[0x30 + i] & 0x80;
            uint8_t *slot = (uint8_t *)self + (self->buttons.current << 8);
            slot[0xc + i] = pressed;
            i++;
        } while (i < (int32_t)self->button_count);
    }

    return 0;
}
