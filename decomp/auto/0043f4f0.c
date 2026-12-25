#include "../types/dialogs.h"

GAME_FN(0x43f4f0, THISCALL, uint32_t, OkDialog_IsIdle, (OkDialog *self)) {
    return self->ok.press_time == 0;
}
