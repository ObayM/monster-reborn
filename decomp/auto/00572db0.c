#include "../cards.h"

/* finds a card in the grave with 56cac0, shows it moving to the hand and puts it there with 568ca0 */
GAME_FN(0x572db0, CDECLCALL, uint32_t, Command_572db0, (void))
{
    uint32_t player = PLAYER, id = CALL_CDECL(0x402460, ARG(1)), step = STEP;
    if (step > 1) { CALL_CDECL(0x5674a0, &MOVING); CALL_CDECL(0x568ca0, player, &MOVING); }
    if (step > 1 || step == 1 && !CALL_CDECL(0x56cac0, player, id, &MOVING)) return END_COMMAND();
    if (step) {
        CALL_CDECL(0x56c870, player, &MOVING);
        show_move(MOVING, player | 0x805c, player | 0x5a);
    }
    return NEXT_STEP();
}
