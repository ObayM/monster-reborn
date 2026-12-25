#include "../types/popup.h"

GAME_FN(0x43e5e0, THISCALL, void, DialogButton_Press, (DialogButton *self)) {
    self->pressed = 1;
    self->press_time = 0x100;
}
