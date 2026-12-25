#include "../decomp.h"

/* Sends the other player a seed for the random numbers. */
GAME_FN(0x5bd2a0, CDECLCALL, uint32_t, Net_SendSeed, (void)) {
    uint32_t v = CALL(Duel_GetSeed);
    Net_OutgoingData = (uint16_t)v;
    Net_Outgoing = 0xf005;
    Net_OutgoingData1 = (uint16_t)(v >> 16);
    return CALL(Net_SendPacket, (uint32_t)0xa58160, (uint32_t)6);
}
