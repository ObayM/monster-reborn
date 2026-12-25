#include "../types/dash_rect.h"

GAME_FN(0x477690, THISCALL, void, DashRect_Update, (DashRect *self)) {
    if (self->animated != 0) {
        self->phase += 1;
    }
}
