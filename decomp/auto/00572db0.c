#include "../cards.h"

/* the named card goes from the graveyard to the bottom of its owner's deck */
GAME_FN(0x572db0, CDECLCALL, uint32_t, Command_GraveToDeckBottom, (void))
{
    uint32_t player = PLAYER;
    uint32_t kind = CALL(Card_FromKind, ARG(1));
    uint32_t step = STEP;

    if (step > 1) {
        CALL(Card_ForgetHistory, &MOVING);
        CALL(Deck_AddAtBottom, player, &MOVING);
    }
    if (step > 1 || (step == 1 && !CALL(Grave_GetCard, player, kind, &MOVING))) return END_COMMAND();

    if (step) {
        CALL(Grave_RemoveCard, player, &MOVING);
        show_move(MOVING, player | 0x805c, player | 0x5a);
    }
    return NEXT_STEP();
}
