#include "../types/game_mouse.h"
#include "../types/phase_buttons.h"

/* picks a phase button from the current phase, and only returns it while the mouse check passes */
GAME_FN(0x481a20, THISCALL, int32_t, PhaseButtons_GetClicked, (PhaseButtons *self)) {
    int32_t hit;
    self->clicked = -1;
    hit = (int32_t)CALL(PhaseButtons_HitTest, self);
    if (self->phase == 2 && hit == 3) {
        if (CALL(Player_CanBattle, GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1) != 0) {
            self->clicked = hit;
        }
    }
    if (self->phase == 3 && hit == 4) {
        self->clicked = hit;
    } else if (hit == 5) {
        self->clicked = hit;
    }
    {
        GameMouse *mouse = Mouse_Object;
        uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, mouse, 0), 0x2c);
        uint32_t res = CALL_THIS(fn, mouse);
        if ((res & 0xff) != 0) {
            return self->clicked;
        }
    }
    return -1;
}
