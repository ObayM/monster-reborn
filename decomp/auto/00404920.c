#include "../cards.h"

/* step 0: move the shown phase on and update the display, then wait until the phase buttons are ready */
GAME_FN(0x404920, CDECLCALL, void, Command_ShowPhase, (uint32_t param)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    if (STEP == 0) {
        volatile uint32_t pad; /* keeps the frame 4 bytes deeper, matching the original's conditional push ebx */
        pad = 0;
        NEXT_STEP();
        if (param == 3) {
            CALL(AttackDisplay_Begin, player);
        } else if ((Duel_Phase & 0xe) == 6) {
            CALL(AttackDisplay_Hide);
        }
        uint16_t word = (uint16_t)(((param & 7) << 1) | (GAME_VAR(uint16_t, ADDR(Duel_Phase)) & 0xfff1));
        GAME_VAR(uint16_t, ADDR(Duel_Phase)) = word;
        CALL(PhaseButtons_Show, Phase_Buttons, player, param);
        return;
    }
    uint32_t buttons = Phase_Buttons;
    uint32_t *vtbl = (uint32_t *)GAME_VAR(uint32_t, buttons);
    uint32_t ready = CALL_THIS(vtbl[1], buttons);
    if ((ready & 0xff) == 0) {
        END_COMMAND();
    }
}
