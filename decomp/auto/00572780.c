#include "../cards.h"

/* sends a card from the fusion deck to the grave, or with ARG(3) out of the game */
GAME_FN(0x572780, CDECLCALL, uint32_t, Command_572780, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, away = ARG(3) & 1, step = STEP;
    if (step == 0) { NEXT_STEP(); return 0; }
    if (step == 1) {
        if (!CALL_CDECL(0x569200, player, &card)) return END_COMMAND();
        CALL_CDECL(0x5675c0, &MOVING, &card);
        show_move(MOVING, player | 0x8018, ((0xe + away) | 0xc020) << 1 | player);
        return NEXT_STEP();
    }
    uint32_t busy = CALL_CDECL(0x44ba10);
    if (busy) return busy;
    if (away) CALL_CDECL(0x56c640, &MOVING, 0); else CALL_CDECL(0x56c590, &MOVING);
    return END_COMMAND();
}
