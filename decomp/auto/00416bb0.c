#include "../types/bust_up.h"

/* a blocking reaction keeps the duel waiting while it is active */
GAME_FN(0x416bb0, THISCALL, uint32_t, BustUpReaction_IsBlocking, (BustUpReaction *self)) {
    if (self->blocking == 0) {
        return 0;
    }
    return self->active;
}
