#include "../types/card_pile.h"

GAME_FN(0x43c710, THISCALL, void, Pile_StartFlash, (Pile *self)) {
    self->mode = PILE_FLASH;
    self->timer = 8;
}
