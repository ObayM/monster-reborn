#include "../cards.h"

GAME_FN(0x5732d0, CDECLCALL, uint32_t, Command_HandToGrave, (void))
{
    uint32_t player = PLAYER, index = ARG(1), flags = ARG(3), step = STEP, state = STATE;
    if (!ARG(2)) return player;
    if (step == 0) return (NEXT_STEP() ^ state) & 0x7f;
    if (step == 1) {
        uint32_t *card = (uint32_t *)(ADDR(Player_Hand) + player * SIDE + index * 4);
        CALL(Card_Copy, &MOVING, card);
        *card &= ~0xfffu;
        show_move(MOVING, SPOT(player, PLACE_HAND, index) | 0x8000, SPOT(MOVING >> 12, PLACE_GRAVE, 1) | 0x8000);
        return NEXT_STEP();
    }
    if (step > 2) { END_COMMAND(); return player; }
    CALL(Hand_CloseGaps, player);
    if (flags & 0x20) MOVING = (MOVING & ~0x80000u) | 0x100000;
    if (flags & 1) MOVING |= 0x400000;
    uint32_t result = CALL(Grave_AddCard, &MOVING);
    END_COMMAND();
    return result;
}
