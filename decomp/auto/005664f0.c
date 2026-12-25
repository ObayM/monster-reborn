#include "../types/keys.h"

/* stops reacting to keys until the next update */
GAME_FN(0x5664f0, THISCALL, void, KeyBindings_IgnoreUntilUpdate, (GameKeys *self)) {
    self->disabled = 1;
}
