#include "../decomp.h"

/* is that one of the owner's face-up monsters, of kind 7 */
GAME_FN(0x57ba90, CDECLCALL, uint32_t, Check_57ba90, (uint8_t *card, uint32_t place))
{
    uint32_t player = place & 0xff, i = place >> 8 & 0xff;
    uint8_t *there = (uint8_t *)(Place_Card + (player & 1) * 0xd44 + i * 0x90);
    if (!(FIELD(uint16_t, there, 0) & 0xfff) || (card[2] & 1) != player || i >= 5 || !(there[6] & 2)) return 0;
    return (uint16_t)CALL(Monster_Race, player, i) == 7;
}
