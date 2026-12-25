#include "../types/duel.h"

/* whether the first one may attack the second one */
GAME_FN(0x56bd80, CDECLCALL, uint32_t, Monster_CanFight, (uint32_t player, uint32_t place, uint32_t other, uint32_t other_place)) {
    Place *attacker = PLACE_OF(player, place);
    Place *defender = PLACE_OF(other, other_place);
    uint32_t a = attacker->card.id;
    uint32_t b = defender->card.id;

    if (b == 0) {
        return 0;
    }
    if ((int16_t)CALL(Card_Kind, b) == KIND_THE_LEGENDARY_FISHERMAN
        && CALL(Terrain_Is, KIND_UMI) != 0
        && defender->face_up
        && CALL(Card_IsProhibited, b, Card_Serial(defender->card.word)) == 0) {
        return 0;
    }
    if (CALL(Monster_IgnoresSpells, player, place) == 0 && (int32_t)CALL(Field_CountAffected, other, KIND_RING_OF_MAGNETISM) > 0) {
        return CALL(Place_CountAffecting, other, other_place, KIND_RING_OF_MAGNETISM);
    }
    if (CALL(Card_IsToon, a) != 0
        && CALL(Card_IsProhibited, a, Card_Serial(attacker->card.word)) == 0
        && CALL(Field_HasActiveToon, other) != 0) {
        if (defender->face_up
            && CALL(Card_IsToon, b) != 0
            && CALL(Card_IsProhibited, b, Card_Serial(defender->card.word)) == 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}
