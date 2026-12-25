#include "../cards.h"

/* draws arg 2 cards one by one, back to step 1 until the count runs out */
GAME_FN(0x571e30, CDECLCALL, uint32_t, Command_Draw, (void))
{
    uint32_t player = PLAYER, step = STEP;
    if (step == 0) {
        NEXT_STEP();
        Player *self = PLAYER_OF(player);
        if (!self->deck_count) {
            self->decked_out = 1;
            END_COMMAND();
        }
        return player * SIDE;
    }
    if (step == 1) {
        CALL(Card_Copy, &MOVING, &PLAYER_OF(player)->deck[0]);
        CALL(Deck_DrawToHand, player, ARG(1));
        show_move(MOVING, player | PLACE_DECK << 1, PILE_SPOT(player, PLACE_HAND, COUNT(player, 4) - 1));
        return NEXT_STEP();
    }
    if (step == 2 && --ARG(2)) {
        uint32_t state = STATE;
        return (GO_TO_STEP(state - 1) ^ state) & 0x7f;
    }
    END_COMMAND();
    return step - 2;
}
