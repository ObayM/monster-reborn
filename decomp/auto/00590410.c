#include "../decomp.h"

GAME_FN(0x590410, CDECLCALL, uint16_t, Run_VanitysFiend, (uint8_t *card))
{
    uint32_t places = 0;
    if (card[4] & 4) return 0;
    for (uint32_t n = 0; n < 2; n++) { uint32_t player = GAME_VAR(uint8_t, Duel_Phase) & 1; if (n) player = 1 - player; for (uint32_t i = 0; i < 5; i++) if (CALL(Target_VanitysFiend, card, i << 8 | player)) places |= 1u << (player * 16 + i); }
    CALL(Field_DestroyBy, card, places);
    return 0;
}
