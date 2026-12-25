#include "../types/duel.h"

/* still waiting for the other player: messages of ours are unanswered, or it's their turn over the network */
GAME_FN(0x5bdad0, CDECLCALL, uint32_t, Net_IsWaiting, (void)) {
    if (Command_State & 0x4000)
        return 0;
    int32_t their_turn = DUEL.phase.over_net && DUEL.phase.player != SEATS.viewer;
    int32_t unanswered = (int32_t)(Pending_Questions << 7) >> 28;   /* NET.unanswered, read with a sign here */
    return unanswered + their_turn > 0;
}
