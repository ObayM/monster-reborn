#include "../cards.h"

/* draws ARG(2) cards, one at a time. With no cards left it marks the player's loss instead */
GAME_FN(0x571e30, CDECLCALL, uint32_t, Command_571e30, (void))
{
    uint32_t player = PLAYER, step = STEP, state;
    if (step == 0) {
        NEXT_STEP();
        if (!(uint8_t)GAME_VAR(uint8_t, Player_DeckCount + player * SIDE)) { GAME_VAR(uint8_t, 0xa55d6d + player * SIDE) |= 1; END_COMMAND(); }
        return player * SIDE;
    }
    if (step == 1) {
        CALL(CopyWord_5675c0, &MOVING, Player_Deck + player * SIDE);
        CALL(sub_5691d0, player, ARG(1));
        show_move(MOVING, player | 0x1a, PILE_SPOT(player, 0xb, COUNT(player, 4) - 1));
        return NEXT_STEP();
    }
    if (step == 2 && --ARG(2)) { state = STATE; return (GO_TO_STEP(state - 1) ^ state) & 0x7f; }
    END_COMMAND();
    return step - 2;
}
