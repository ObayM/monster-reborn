#include "../decomp.h"

/* is there a monster face up that passes 56c510 */
GAME_FN(0x57aec0, CDECLCALL, uint32_t, Check_57aec0, (uint32_t a, uint32_t place))
{
    uint32_t player = place & 0xff, i = place >> 8 & 0xff;
    if (i >= 5) return 0;
    uint8_t *card = (uint8_t *)(Place_Card + (player & 1) * 0xd44 + i * 0x90);
    if (!(FIELD(uint32_t, card, 0) & 0xfff) || !CALL(Place_CanBeTargeted, player, i)) return 0;
    return card[6] >> 1 & 1;
}
