#include "../cards.h"

/* sends card ARG(1) of the deck to the grave, with the flags ARG(3) asks for */
GAME_FN(0x5732d0, CDECLCALL, uint32_t, Command_5732d0, (void))
{
    uint32_t player = PLAYER, i = ARG(1), how = ARG(3), step = STEP, state = STATE;
    if (!ARG(2)) return player;
    if (step == 0) return (NEXT_STEP() ^ state) & 0x7f;
    if (step == 1) {
        uint32_t *card = (uint32_t *)(0xa56434 + player * SIDE + i * 4);
        CALL(CopyWord_5675c0, &MOVING, card);
        *card &= ~0xfffu;
        show_move(MOVING, SPOT(player, 0xb, i) | 0x8000, (MOVING >> 12 & 1) | 0x805c);
        return NEXT_STEP();
    }
    if (step > 2) { END_COMMAND(); return player; }
    CALL(List_RemoveEmpty, player);
    if (how & 0x20) MOVING = (MOVING & ~0x80000u) | 0x100000;
    if (how & 1) MOVING |= 0x400000;
    uint32_t r = CALL(Card_AppendEntry, &MOVING);
    END_COMMAND();
    return r;
}
