#include "../types/duel.h"

GAME_FN(0x57ae20, CDECLCALL, uint32_t, Target_FaceUpMonster, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    if (place >= PLACE_SPELL) {
        return 0;
    }
    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) {
        return 0;
    }
    if (!CALL(Place_CanBeTargeted, player, place)) {
        return 0;
    }
    if ((CALL(Card_Type, effect->id) & 0xffff) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place)) {
        return 0;
    }
    return spot->face_up;
}
