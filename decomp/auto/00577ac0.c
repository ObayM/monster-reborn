#include "../decomp.h"

/* into the deck of the player who doesn't have it now */
GAME_FN(0x577ac0, CDECLCALL, uint32_t, Place_SendToOtherDeckBy, (uint32_t card, uint32_t player, uint32_t place))
{
    uint32_t bit = 1u << (player * 16 + place & 31);
    uint32_t owner = GAME_VAR(uint32_t, ADDR(Place_Card) + (player & 1) * 0xd44 + place * 0x90) >> 12 & 1;
    return (CALL(Field_SendCards, card, bit, 0xd, owner == player ? 0x20000 : 0) & bit) != 0;
}
