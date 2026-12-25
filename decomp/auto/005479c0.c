#include "../types/pad.h"

/* returns the impl's button snapshot, 0 when there is none */
GAME_FN(0x5479c0, THISCALL, uint32_t, Pad_GetButtons, (Pad *self)) {
    if (self->impl == NULL)
        return 0;
    return VCALL(self->impl, PAD_GET_BUTTONS);
}
