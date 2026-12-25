#include "../types/chain_mark.h"

/* lets the chain number carry on fading in after it waited at its full time */
GAME_FN(0x41f800, THISCALL, void, ChainMark_Resume, (ChainMark *self)) {
    self->resume = 1;
}
