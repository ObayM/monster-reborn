#include "../decomp.h"

/* Targets a face-up level 4 monster of the other player */
GAME_FN(0x57bfb0, CDECLCALL, uint32_t, Target_FourStarredLadybug, (uint8_t *effect, uint32_t target)) {
    const uint8_t *table = (const uint8_t *)&GAME_VAR(uint8_t, ADDR(Place_Card));
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t flag = player & 1;
    uint32_t offset = place * 0x90 + flag * 0xd44;
    uint32_t card_id = *(const uint16_t *)(table + offset) & 0xfff;

    if (place >= 5)
        return 0;
    if (card_id == 0)
        return 0;
    if (CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;
    if (player != 1 - (effect[2] & 1))
        return 0;
    if ((table[offset + 6] & 2) == 0)
        return 0;
    return (uint16_t)CALL(Card_Level, card_id) == 4;
}
