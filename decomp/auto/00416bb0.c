#include "../decomp.h"

/* returns self->byte4 if the flag byte at self+0x1c is set, otherwise 0 */
GAME_FN(0x416bb0, THISCALL, uint32_t, BustUpReaction_IsBlocking, (uint8_t *self)) {
    if (self[0x1c] == 0) {
        return 0;
    }
    return self[0x04];
}
