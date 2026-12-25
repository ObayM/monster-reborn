#include "../cards.h"

GAME_FN(0x5732d0, CDECLCALL, uint32_t, Command_HandToGrave, (void))
{
    uint32_t player = PLAYER, i = ARG(1), how = ARG(3), step = STEP, state = STATE;
    if (!ARG(2)) return player;
    if (step == 0) return (NEXT_STEP() ^ state) & 0x7f;
    if (step == 1) {
        uint32_t *card = (uint32_t *)(ADDR(Player_Hand) + player * SIDE + i * 4);
        CALL(Card_Copy, &MOVING, card);
        *card &= ~0xfffu;
        show_move(MOVING, SPOT(player, 0xb, i) | 0x8000, (MOVING >> 12 & 1) | 0x805c);
        return NEXT_STEP();
    }
    if (step > 2) { END_COMMAND(); return player; }
    CALL(Hand_CloseGaps, player);
    if (how & 0x20) MOVING = (MOVING & ~0x80000u) | 0x100000;
    if (how & 1) MOVING |= 0x400000;
    uint32_t r = CALL(Grave_AddCard, &MOVING);
    END_COMMAND();
    return r;
}
