#include "../cards.h"

/* a card from the fusion pile goes to the graveyard, or to the banished zone when asked to */
GAME_FN(0x572780, CDECLCALL, uint32_t, Command_FusionToGrave, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, away = ARG(3) & 1, step = STEP;
    if (step == 0) { NEXT_STEP(); return 0; }
    if (step == 1) {
        if (!CALL(Fusion_RemoveCard, player, &card)) return END_COMMAND();
        CALL(Card_Copy, &MOVING, &card);
        show_move(MOVING, player | 0x8018, ((0xe + away) | 0xc020) << 1 | player);
        return NEXT_STEP();
    }
    uint32_t busy = CALL(DuelField_IsBusy);
    if (busy) return busy;
    if (away) CALL(Banished_AddCard, &MOVING, 0);
    else CALL(Grave_AddCard, &MOVING);
    return END_COMMAND();
}
