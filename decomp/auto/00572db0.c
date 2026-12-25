#include "../cards.h"

GAME_FN(0x572db0, CDECLCALL, uint32_t, Command_GraveToDeckBottom, (void))
{
    uint32_t player = PLAYER, id = CALL(Card_FromKind, ARG(1)), step = STEP;
    if (step > 1) { CALL(Card_ForgetHistory, &MOVING); CALL(Deck_AddAtBottom, player, &MOVING); }
    if (step > 1 || step == 1 && !CALL(Grave_GetCard, player, id, &MOVING)) return END_COMMAND();
    if (step) {
        CALL(Grave_RemoveCard, player, &MOVING);
        show_move(MOVING, player | 0x805c, player | 0x5a);
    }
    return NEXT_STEP();
}
