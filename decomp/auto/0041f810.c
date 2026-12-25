#include "../types/chain_mark.h"

/* active and either still waiting to be resumed or not yet fully faded in */
GAME_FN(0x41f810, THISCALL, uint32_t, ChainMark_IsAnimating, (ChainMark *self)) {
    return self->active != 0 && (self->resume != 0 || self->time != 0x80);
}
