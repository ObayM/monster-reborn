#include "../decomp.h"

GAME_FN(0x580d20, CDECLCALL, uint32_t, CanUse_TributeToTheDoomed, (uint8_t *card, uint32_t a, uint32_t itself))
{
    return CALL(Hand_HasEnough, card[2] & 1, 1, itself ? FIELD(uint16_t, card, 0) : 0, 0, 0) != 0;
}
