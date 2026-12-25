#include "../types/duel.h"

/* Gamble: the other player must hold at least six cards, and this side's hand and deck five between them */
GAME_FN(0x582370, CDECLCALL, uint32_t, CanUse_Gamble, (Effect *effect, Effect *cause, uint32_t flag)) {
    if (flag != 0)
        return 0;

    uint32_t player = FIELD(uint8_t, effect, 2) & 1u;
    uint32_t other = (0xffffffffu - player) & 1u;

    if (*(uint8_t *)(ADDR(Player_HandCount) + other * 0xd44u) < 6u)
        return 0;

    uint32_t word = *(uint16_t *)(ADDR(Player_HandCount) + player * 0xd44u);
    uint32_t hand_count = word & 0xffu;
    if (hand_count > 2u)
        return 0;

    uint32_t deck_count = word >> 8;
    return (int32_t)deck_count >= (int32_t)(5u - hand_count);
}
