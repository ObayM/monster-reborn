#include "../decomp.h"

/* the card's flag 2 is set and the opponent has a monster */
GAME_FN(0x57f240, CDECLCALL, uint32_t, Check_57f240, (uint8_t *card, uint32_t a, uint32_t b))
{
    uint32_t place = FIELD(uint16_t, card, 2), player = place & 1;
    if (b || !(GAME_VAR(uint8_t, Place_FlagsHigh + player * 0xd44 + (place >> 1 & 0x1f) * 0x90) & 2)) return 0;
    for (uint32_t i = 0; i < 5; i++) if (GAME_VAR(uint32_t, Place_Card + (1 - player) * 0xd44 + i * 0x90) & 0xfff) return 1;
    return 0;
}
