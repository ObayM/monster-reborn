#include "../decomp.h"

/* sends the card in a place wherever asked, flagged when it changes hands */
GAME_FN(0x577ca0, CDECLCALL, uint32_t, Place_SendBy,
        (uint16_t *card, uint32_t player, uint32_t place, uint32_t from, uint32_t destination))
{
    uint32_t bit = 1u << ((player * 16 + place) & 31);
    return (CALL(Field_SendCards, card, bit, destination, player != from ? 0x20000 : 0) & bit) != 0;
}
