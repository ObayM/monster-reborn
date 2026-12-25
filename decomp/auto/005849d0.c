#include "../decomp.h"

/* 5751e0 on every monster that is face up in attack position and of kind 1 */
GAME_FN(0x5849d0, CDECLCALL, uint16_t, Effect_5849d0, (uint8_t *card))
{
    uint32_t place = FIELD(uint16_t, card, 2);
    if (card[4] & 4 || (GAME_VAR(uint32_t, Place_Card + (place & 1) * 0xd44 + (place >> 1 & 0x1f) * 0x90) & 0xfff) != FIELD(uint16_t, card, 0)) return 0;
    for (uint32_t player = 0; player < 2; player++) for (uint32_t i = 0; i < 5; i++) { uint8_t *there = (uint8_t *)(Place_Card + player * 0xd44 + i * 0x90); if ((there[6] & 3) == 2 && FIELD(uint32_t, there, 0) & 0xfff && (uint16_t)CALL(Monster_Race, player, i) == 1) CALL(Effect_SwitchPosition, card, player, i, 0, 0); }
    return 0;
}
