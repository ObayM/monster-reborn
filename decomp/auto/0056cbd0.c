#include "../decomp.h"

/* counts cards in a player's list whose id (low 16 bits) equals the given value */
GAME_FN(0x56cbd0, CDECLCALL, int32_t, Player_CountCardsWithId_56cbd0, (uint32_t player, int32_t id)) {
    uint32_t off = (player & 1) * 0xd44;
    int32_t count = 0;
    int32_t i = 0;
    if (GAME_VAR(uint8_t, 0xa55d6a + off) == 0)
        return 0;
    do {
        uint16_t w = FIELD(uint16_t, (uint8_t *)0xa566f0 + off, i * 4);
        uint16_t r = (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)(w & 0xfff));
        if (r == (uint16_t)id)
            count++;
        i++;
    } while (i < (int32_t)GAME_VAR(uint8_t, 0xa55d6a + off));
    return count;
}
