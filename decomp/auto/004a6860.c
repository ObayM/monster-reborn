#include "../types/direct_input.h"

/* polls the keyboard device (vtbl 0x1c = Acquire, 0x24 = GetDeviceData) into the current half of the
 * double key state; a lost read (0x8007001e) is answered by reacquiring, any other failure clears
 * that half and reports failure, only a successful read returns 0 */

/* zeroes the current half of the double key state */
static void Clear_Current_Keys(DirectKeyboard *self)
{
    uint32_t *page = (uint32_t *)self->keys.down[self->keys.current];
    for (uint32_t i = 0x40; i != 0; i--)
        *page++ = 0;
}

GAME_FN(0x4a6860, THISCALL, uint32_t, DirectKeyboard_Poll, (DirectKeyboard *self)) {
    if (self->device == 0)
        return 1;
    self->keys.current = 1 - self->keys.current;
    for (;;) {
        uint32_t *device = (uint32_t *)self->device;
        if (self->acquired == 0) {
            if (CALL_STD(((uint32_t *)*device)[0x1c / 4], device) != 0)
                break;
            self->acquired = 1;
            continue;
        }
        uint8_t *state = self->keys.down[self->keys.current];
        uint32_t result = CALL_STD(((uint32_t *)*device)[0x24 / 4], device, 0x100, state);
        if (result != 0x8007001e) {
            if (result == 0)
                return 0;
            Clear_Current_Keys(self);
            self->acquired = 0;
            return 1;
        }
        device = (uint32_t *)self->device;   /* the read may have let go of the device */
        if (CALL_STD(((uint32_t *)*device)[0x1c / 4], device) != 0)
            break;
    }
    self->acquired = 0;
    Clear_Current_Keys(self);
    return 1;
}
