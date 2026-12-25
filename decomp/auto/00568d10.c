#include "../decomp.h"

/* adds a card to a player's fusion pile. The graveyard and fusion counts of a player sit together in one
 * word: the low byte (the graveyard count) comes back, the high byte (how full the fusion pile is) counts up */
GAME_FN(0x568d10, CDECLCALL, uint32_t, Fusion_AddCard, (uint32_t player, uint32_t *card)) {
    uint32_t side = player & 1u;
    uint16_t *counts = (uint16_t *)(ADDR(Player_GraveCount) + side * 0xd44u);
    uint32_t word = *counts;
    uint32_t dest = ADDR(Player_Fusion) + side * 0xd44u + (word >> 8) * 4u;

    CALL(Card_Copy, dest, card);

    word = *counts;
    *counts = (uint16_t)(((word & 0xff00u) + 0x100u) ^ (word & 0xffu));
    return word & 0xffu;
}
