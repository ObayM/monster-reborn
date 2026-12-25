#include "../types/duel.h"
#include "../types/phase_buttons.h"

/* shows the new-turn banner: records the player and runs the layout's animation for slots 1,3,5,7,9,
 * offset by 10 when the turn goes to the player not on this screen */
GAME_FN(0x480bc0, THISCALL, void, PhaseName_ShowTurn, (PhaseName *self, uint32_t player)) {
    self->player = player;
    self->phase = 6;
    self->time = 0;
    for (uint32_t index = 1; (int32_t)index < 10; index += 2) {
        Layout *pictures = &self->pictures;
        uint32_t variant = player == (SEATS.viewer ^ 1) ? 10 : 0;
        uint32_t vtable = FIELD(uint32_t, pictures, 0);
        CALL_THIS(vtable + 8 ? FIELD(uint32_t, vtable, SCREEN_OBJECT_UPDATE) : 0, pictures, index + variant + 0x1a, 0xffffffff);
    }
}
