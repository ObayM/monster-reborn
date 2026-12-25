#include "../decomp.h"

/* Cheerful Coffin: only usable while there is a monster in the hand */
GAME_FN(0x580de0, CDECLCALL, uint32_t, CanUse_CheerfulCoffin, (uint8_t *effect)) {
    uint32_t player = effect[2] & 1;
    uint32_t hand_count = ((uint8_t *)ADDR(Player_HandCount))[player * 3396];
    if (hand_count == 0)
        return 0;
    uint32_t i = 0;
    for (;;) {
        uint16_t card = *(uint16_t *)(ADDR(Player_Hand) + 4u * (i + 849u * player));
        if ((uint16_t)CALL(Card_Type, (uint32_t)(card & 0xfff)) < 0x15)
            return 1;
        i++;
        player = effect[2] & 1;
        hand_count = ((uint8_t *)ADDR(Player_HandCount))[player * 3396];
        if ((int32_t)i >= (int32_t)hand_count)
            break;
    }
    return 0;
}
