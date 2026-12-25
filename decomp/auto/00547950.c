#include "../types/pad.h"

/* makes sure an impl exists, creating it if needed, then polls it */
GAME_FN(0x547950, THISCALL, uint32_t, Pad_Poll, (Pad *self)) {
    if (self->impl == NULL && CALL(Pad_CreateDevice, self) != 0)
        return 0xffffffff;
    return VCALL(self->impl, PAD_POLL);
}
