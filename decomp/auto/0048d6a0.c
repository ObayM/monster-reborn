#include "../pixels.h"
#include "../types/tutorial.h"

/* the duel field is drawn with mask 8 while locked, mask 1 when the player may act again */
GAME_FN(0x48d6a0, THISCALL, void, Tutorial_SetLock, (Tutorial *self, uint32_t value)) {
    self->lock = value;
    if (value == 0) {
        CALL(DuelField_SetDrawMask, 1);
        return;
    }
    CALL(DuelField_SetDrawMask, 8);
}
