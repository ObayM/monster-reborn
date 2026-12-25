#include "../types/trunk_panel.h"

/* starts opening or closing the trunk panel and plays a sound */
GAME_FN(0x46cea0, THISCALL, uint32_t, TrunkPanel_Toggle, (TrunkPanel *self)) {
    self->sliding = self->open == 0 ? 1 : 2;
    self->toggled = 1;
    return CALL(Sound_Play, 0x10000010, 0);
}
