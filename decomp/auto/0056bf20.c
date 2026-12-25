#include "../types/duel.h"

/* whether the monster may attack the player directly: the other side must be unable to block */
GAME_FN(0x56bf20, CDECLCALL, uint32_t, Monster_CanHitPlayer, (uint32_t player, int32_t place)) {
    uint32_t other = ~player & 1;
    for (int32_t i = 0; i < 5; i++) {
        uint32_t id = PLACE_OF(other, i)->card.id;
        if (id == 0) {
            continue;
        }
        if ((uint16_t)CALL(Card_Kind, id) != KIND_THE_LEGENDARY_FISHERMAN) {
            return 0;
        }
        if (CALL(Terrain_Is, KIND_UMI) == 0) {
            return 0;
        }
        if (!PLACE_OF(other, i)->face_up) {
            return 0;
        }
    }
    Place *attacker = PLACE_OF(player, place);
    return (uint16_t)CALL(Card_Kind, attacker->card.id) != KIND_ZOMBYRA_THE_DARK;
}
