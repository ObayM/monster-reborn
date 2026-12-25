#include "../types/duel.h"

/* which hand card to pay with or throw away */
GAME_FN(0x5af370, CDECLCALL, uint32_t, Cpu_PickDiscard, (uint32_t player)) {
    if ((int32_t)CALL(Hand_FindKind, player, KIND_MONSTER_REBORN) >= 0 ||
        (int32_t)CALL(Hand_FindKind, player, KIND_PREMATURE_BURIAL) >= 0 ||
        CALL(Cpu_HasUsable, player, KIND_CALL_OF_THE_HAUNTED) != 0) {
        if ((int32_t)CALL(Field_CountFreeZones, player) > 0) {
            uint32_t pick = CALL(Cpu_PickStrongestInHand, ADDR(Player_LifePoints), player);
            if ((int32_t)pick >= 0)
                return pick;
        }
    }

    uint32_t base = (player & 1) * 0xd44u;
    uint8_t *hand_count = (uint8_t *)ADDR(Player_HandCount) + base;
    uint16_t *hand = (uint16_t *)ADDR(Player_Hand) + (base >> 1);
    uint8_t count = *hand_count;
    if (count != 0) {
        uint32_t i = 0;
        for (;;) {
            uint32_t word = hand[i * 2] & 0xfff;
            if ((uint16_t)CALL(Card_Kind, word) == KIND_SINISTER_SERPENT)
                return i;
            count = *hand_count;
            i++;
            if ((int32_t)i >= (int32_t)(uint32_t)count)
                break;
        }
    }
    return CALL(Cpu_PickWeakestInHand, ADDR(Player_LifePoints), player);
}
