#include "../cards.h"

/* A card on the table is banished. */
GAME_FN(0x5710f0, CDECLCALL, uint32_t, Command_PlaceToBanished, (void))
{
    uint32_t player = PLAYER, place = ARG(1), kind = ARG(2), step = STEP;
    if (step > 1) return step - 1;
    if (step) {
        uint32_t busy = CALL(DuelField_IsBusy);
        return busy ? busy : END_COMMAND();
    }
    Place *spot = PLACE_OF(player, place);
    if (!spot->card.id) return END_COMMAND();
    if (kind == KIND_LEFT_LEG_OF_THE_FORBIDDEN_ONE) {
        uint32_t *data = (uint32_t *)CALL(Card_At, player, place, 0);
        *data = (*data & ~0x80000u) | 0x100000;
    }
    if (kind == KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE) {
        uint32_t *data = (uint32_t *)CALL(Card_At, player, place, 0);
        *data = (*data & ~0x100000u) | 0x80000;
    }
    CALL(Card_Copy, &MOVING, spot);
    CALL(Place_MoveToBanished, player, place);
    show_move(MOVING, (place & 0xff) << 6 | player, (MOVING >> 12 & 1) | 0x805e);
    return NEXT_STEP();
}
