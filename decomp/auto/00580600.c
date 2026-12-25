#include "../types/duel.h"

/* Polymerization can be used if the fusion deck holds a card the player's monsters can make */
GAME_FN(0x580600, CDECLCALL, uint32_t, CanUse_Polymerization, (Effect *effect)) {
    uint16_t from = effect->from;
    uint32_t player = (((uint32_t)from >> 14) & 1) ^ ((uint32_t)from & 1);

    if (CALL(Player_CanSpecialSummon, player) == 0) {
        return 0;
    }

    if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
        CALL(Hint_Set, KIND_FLAME_SWORDSMAN);
    }

    /* one word holds a player's grave count in the low byte and his fusion deck count in the high one;
     * Player_Fusion lies 0x6a2 words past Player_GraveCount, one Player apart */
    volatile uint16_t *count_word = &Player_GraveCount + player * 0x6a2;
    volatile uint16_t *entry = &Player_Fusion + player * 0x6a2;

    uint16_t counts = *count_word;
    if ((counts & 0xff00) == 0) {
        return 0;
    }

    uint32_t material[2];
    int32_t i = 0;
    for (;;) {
        uint16_t card = *entry;
        if (CALL(Fusion_CanMake, player, (uint32_t)card & 0xfff, material) != 0) {
            return 1;
        }

        counts = *count_word;
        i++;
        entry += 2;

        if (!(i < (int32_t)((uint32_t)counts >> 8))) {
            break;
        }
    }

    return 0;
}
