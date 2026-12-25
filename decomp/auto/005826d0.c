#include "../types/duel.h"

/* Needs a spell card in hand to send to the graveyard */
GAME_FN(0x5826d0, CDECLCALL, uint32_t, CanUse_TypeZeroMagicCrusher, (uint8_t *card, uint32_t unused, uint32_t flag))
{
    if (flag)
        return 0;
    for (int32_t i = 0; i < PLAYER_OF(card[2] & 1)->hand_count; i++)
        if ((uint16_t)CALL(Card_Type, GAME_VAR(uint16_t, ADDR(Player_Hand) + (card[2] & 1) * 0xd44 + i * 4) & 0xfff) == TYPE_SPELL)
            return 2;
    return (FIELD(uint16_t, card, 2) & 0x3000) != 0x1000;
}
