#include "../types/duel.h"
#include "../types/phase_buttons.h"

/* one step of the buttons' reveal and glow animation */
GAME_FN(0x481370, THISCALL, void, PhaseButtons_Update, (PhaseButtons *self)) {
    int32_t reveal = self->reveal;
    if (reveal < 0x200) {
        reveal += 8;
        self->reveal = reveal;
        if (reveal == 0x200) {
            VCALL(&self->pictures, 0x14, 0);
            if (self->phase != -1) {
                CALL(PhaseName_Show, &self->name, self->player, self->phase);
                self->glow = 0;
            }
        }
    } else {
        int32_t glow = self->glow;
        if (glow < 0x100) {
            if (self->phase == PHASE_BATTLE && glow >= 0x40 && glow < 0x80)
                self->glow = glow + 4;
            else
                self->glow = glow + 8;
            return;
        }
        glow += 8;
        self->glow = glow;
        if (glow >= 0x400)
            self->glow = 0x100;
    }
}
