#include "../cards.h"

/* takes card ARG(1) out of the deck into its owner's hand */
GAME_FN(0x5735d0, CDECLCALL, uint32_t, Command_5735d0, (void))
{
    uint32_t player = PLAYER, i = ARG(1), step = STEP;
    if (step == 2) {
        CALL(List_RemoveEmpty, player);
        CALL_CDECL(ARG(2) ? AT_Stack_Push : AT_CopyWordAndAdvance_568ca0, MOVING >> 12 & 1, &MOVING);
    }
    if (step > 1) return END_COMMAND();
    if (!step) NEXT_STEP();
    uint32_t *card = (uint32_t *)(Player_Hand + player * SIDE + i * 4);
    CALL(CopyWord_5675c0, &MOVING, card);
    *card &= ~0xfffu;
    show_move(MOVING, SPOT(player, 0xb, i) | 0x8000, SPOT(MOVING >> 12, 0xd, !ARG(2)));
    return NEXT_STEP();
}
