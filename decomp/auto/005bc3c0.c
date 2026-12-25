#include "../types/net.h"

/* the word at a player's banished count, the bits of Player_Endings are in its high byte */
#define ENDINGS(player) (*(uint16_t *)(ADDR(Player_BanishedCount) + (uint32_t)(player) * sizeof(Player)))

/* the duel is over: post Exodia and Destiny Board wins, record the match result and show it,
 * or tell the other player the result over the net, then go on to the turn's next step */
GAME_FN(0x5bc3c0, CDECLCALL, uint32_t, Duel_Finish, (void)) {
    if (DUEL.phase.over_net && NET.other_finished)
        return 1;

    uint32_t step = Duel_TurnStep >> 8;
    if (step == 0) {
        if ((Player_BanishedCount & 0x200) || (Player1_BanishedCount & 0x200)) {
            uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
            uint32_t viewer = seats & 1;
            uint32_t player = (ENDINGS(viewer) & 0x200) ? viewer : ~seats & 1;
            CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_EXODIA), 0, 0, 0);
        }
        if ((Player_BanishedCount & 0x400) || (Player1_BanishedCount & 0x400)) {
            uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
            uint32_t viewer = seats & 1;
            uint32_t player = (ENDINGS(viewer) & 0x400) ? viewer : ~seats & 1;
            CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_DESTINY_BOARD), 0, 0, 0);
        }
        CALL(Match_AddResult, (Duel_Phase >> 6) & 3);
        uint32_t result = (Duel_Phase >> 6) & 3;
        if (result == RESULT_WON) {
            uint32_t number = GAME_VAR(uint32_t, ADDR(Duel_Seats)) << 15 | EVENT_SHOW_RESULT;
            CALL(Event_Post, number, 0, 0, 0);
        } else if (result == RESULT_LOST) {
            uint32_t number = GAME_VAR(uint32_t, ADDR(Duel_Seats)) << 15 | EVENT_SHOW_RESULT;
            CALL(Event_Post, number, 1, 0, 0);
        } else if (result == RESULT_DRAW) {
            uint32_t number = GAME_VAR(uint32_t, ADDR(Duel_Seats)) << 15 | EVENT_SHOW_RESULT;
            CALL(Event_Post, number, 2, 0, 0);
        }
    } else if (step == 1) {
        if (Event_Count != 0)
            return 0;
        if (!DUEL.phase.over_net)
            return 1;
        CALL(Net_SendWords, NET_RESULT, (Duel_Phase >> 6) & 3, 0, 0);
    } else {
        return 0;
    }

    uint16_t turn_step = Duel_TurnStep;
    Duel_TurnStep = (uint16_t)(((turn_step & 0xff00) + 0x100) ^ (turn_step & 0xff));
    return 0;
}
