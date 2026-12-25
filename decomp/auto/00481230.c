#include "../types/phase_buttons.h"

GAME_FN(0x481230, THISCALL, void, PhaseButtons_Show, (PhaseButtons *self, uint32_t id, uint32_t param)) {
    if (self->player != id) {
        self->reveal = 0;
        CALL(PhaseName_ShowTurn, &self->name, id);
        CALL(Sound_Play, 0x10000005, 0);
        self->player = id;
        self->phase = param;
        return;
    }
    CALL(PhaseName_Show, &self->name, id, param);
    self->phase = param;
    self->player = id;
    self->glow = 0;
}
