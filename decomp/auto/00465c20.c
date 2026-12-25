#include "../types/deck_table.h"

GAME_FN(0x465c20, THISCALL, void, CardEntry_Construct, (CardEntry *self)) {
    self->card = -1;
    self->count = 0;
    self->first = -1;
}
