#include "../types/duel.h"

/* picks where to summon a monster: 0 face up in attack position, 1 set, or the caller's fallback */
GAME_FN(0x5ae270, CDECLCALL, int32_t, Cpu_PickSummonPosition, (uint32_t player, uint32_t card, int32_t may_set, int32_t fallback)) {
    int32_t face_down_possible = 1;
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) <= 0) {
        face_down_possible = may_set;
    }
    uint16_t kind = CALL(Card_Kind, card) & 0xffff;
    switch (kind) {
    case KIND_COPYCAT: case KIND_RELINQUISHED: case KIND_DARK_MAGICIAN_KNIGHT: case KIND_TIME_WIZARD:
    case KIND_DREAM_CLOWN: case KIND_CANNON_SOLDIER: case KIND_SENJU_OF_THE_THOUSAND_HANDS:
    case KIND_SONIC_BIRD: case KIND_BERFOMET: case KIND_BLIZZARD_DRAGON: case KIND_SLATE_WARRIOR:
    case KIND_THOUSAND_EYES_RESTRICT: case KIND_RAPID_FIRE_MAGICIAN: case KIND_BREAKER_THE_MAGICAL_WARRIOR:
        if (face_down_possible == 0) {
            return 0;
        }
        break;
    case KIND_THE_LEGENDARY_FISHERMAN: case KIND_DIVINE_DRAGON_AQUABIZARRE:
        if (face_down_possible == 0) {
            if (CALL(Terrain_Is, KIND_UMI) != 0) {
                return 0;
            }
            if (CALL(Cpu_LikesFaceDown, card) != 0) {
                return 1;
            }
        }
        break;
    default:
        if (face_down_possible == 0 && CALL(Cpu_LikesFaceDown, card) != 0) {
            return 1;
        }
        break;
    }
    uint32_t defense = CALL(Card_Defense, card) & 0xffff;
    uint32_t attack = CALL(Card_Attack, card) & 0xffff;
    int32_t position = (int32_t)CALL(Cpu_JudgePosition, player, attack, defense);
    if (position == -1) {
        position = fallback;
    }
    return position;
}
