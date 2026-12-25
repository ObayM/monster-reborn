#include "../types/asset_list.h"
#include "../types/phase_buttons.h"

/* sets the phase the banner shows; for phase 3 it steps through three pictures and plays a sound */
GAME_FN(0x480b40, THISCALL, void, PhaseName_Show, (PhaseName *self, uint32_t player, int32_t phase)) {
    self->player = player;
    self->phase = phase;
    self->time = 0;
    if (phase == 3) {
        volatile uint32_t pad[2];
        pad[0] = 0;
        pad[1] = 0;
        Layout *pictures = &self->pictures;
        for (int32_t i = 1; i < 7; i += 2) {
            uint32_t other = ~Duel_Seats & 1;   /* the player not on this screen */
            uint32_t for_other = (player == other) ? 1 : 0;
            VCALL(pictures, ASSETLIST_USE, for_other * 7 + i + 0xc, 0xffffffff);
        }
        CALL(Sound_Play, 0x10000011, 0);
        pad[0] = 0;
        pad[1] = 0;
    }
}
