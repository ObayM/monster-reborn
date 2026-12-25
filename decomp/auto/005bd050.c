#include "../decomp.h"

GAME_FN(0x5bd050, CDECLCALL, uint32_t, Net_SendWords, (uint32_t message, uint32_t word1, uint32_t word2, uint32_t word3))
{
    uint16_t words[3];
    words[0] = (uint16_t)word1;
    words[1] = (uint16_t)word2;
    words[2] = (uint16_t)word3;
    return CALL(Net_Send, message, words, 6, ((uint32_t)(uint16_t)word1 << 16) | (uint16_t)message);
}
