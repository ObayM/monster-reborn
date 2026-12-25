#include "../types/card_pile.h"

GAME_FN(0x43c720, THISCALL, void, Pile_StartShuffle, (Pile *self)) {
    self->mode = PILE_SHUFFLE;
    self->timer = 0x140;
}
