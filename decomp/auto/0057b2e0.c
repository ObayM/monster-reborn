#include "../types/duel.h"

/* Enemy Controller: a face-up monster in attack position of the other player */
GAME_FN(0x57b2e0, CDECLCALL, uint32_t, Target_EnemyController, (Effect *effect, uint32_t spot)) {
    uint32_t place = spot >> 8 & 0xff;
    uint32_t player = spot & 0xff;

    if (place >= 5) return 0;
    if (player == effect->player) return 0;

    Place *slot = PLACE_OF(player, place);
    if (slot->card.id == 0) return 0;
    if (!slot->face_up) return 0;

    uint32_t allowed = CALL(Place_CanBeTargeted, player, place);
    if (allowed == 0) return 0;

    /* the upper half of the result goes into the kind as well */
    uint32_t kind = (allowed & 0xffff0000u) | effect->id;
    if ((uint16_t)CALL(Card_Type, kind) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;

    return slot->defense ^ 1u;
}
