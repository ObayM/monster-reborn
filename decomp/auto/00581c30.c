#include "../decomp.h"

GAME_FN(0x581c30, CDECLCALL, uint32_t, CanUse_ShallowGrave, (uint8_t *card))
{
    if (!CALL(Player_CanSpecialSummon, card[2] & 1)) return 0;
    for (uint32_t player = 0; player < 2; player++) { if (!CALL(Field_CountFreeZones, player)) return 0; uint32_t kind = CALL(Card_Kind, FIELD(uint16_t, card, 0)); if (!CALL(Selection_Build, player, kind, 0)) return 0; }
    return 1;
}
