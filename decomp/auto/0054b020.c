#include "../types/mouse.h"

/* clears the old press flags */
GAME_FN(0x54b020, THISCALL, void, Mouse_ForgetPresses, (Mouse *self)) {
    self->old_right = 0;
    self->old_left = 0;
}
