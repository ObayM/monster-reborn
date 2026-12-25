#include "../types/net.h"

/* one step of the turn: first whatever is still going on, then the player's or the computer's own step */
GAME_FN(0x5bc620, THISCALL, uint32_t, Duel_RunTurn, (uint32_t self)) {
    uint32_t player = DUEL.phase.player;
    uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));

    if ((seats & 0x180) == 0x80)        /* a replay */
        return (seats >> 9) & 1;

    if ((DUEL.phase.over_net && NET.other_finished) || DUEL.is_over)
        return 1;

    if (CALL(Dialog_Run))
        return 0;
    if (CALL(Question_Run))
        return 0;
    if (CALL(Summon_Run))
        return 0;
    if (CALL(Menu_Run))
        return 0;
    if (CALL(Chain_Run))
        return 0;
    if (CALL(Field_Settle))
        return 0;
    if (CALL(Duel_CheckWin))
        return 1;

    seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
    if (((seats & 0xff) >> 1 & 3) >> (player & 31) & 1) {
        CALL(Cpu_RunTurn);
        return 0;
    }
    if (DUEL.phase.over_net && player == (~seats & 1)) {
        CALL_CDECL(AT_Pending_Run);
        return 0;
    }
    CALL(Player_RunTurn);
    return 0;
}
