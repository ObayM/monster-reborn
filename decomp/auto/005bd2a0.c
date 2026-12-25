#include "../types/net.h"

/* Sends the other player a seed for the random numbers. */
GAME_FN(0x5bd2a0, CDECLCALL, uint32_t, Net_SendSeed, (void)) {
    uint32_t seed = CALL(Duel_GetSeed);
    Net_OutgoingData = (uint16_t)seed;
    Net_Outgoing = NET_SEED;
    Net_OutgoingData1 = (uint16_t)(seed >> 16);
    return CALL(Net_SendPacket, ADDR(Net_Outgoing), 6);
}
