#include "../types/panel.h"

GAME_FN(0x462590, THISCALL, uint32_t, Panel_GetMouse, (Panel *self)) {
    return self->mouse;
}
