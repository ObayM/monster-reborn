#include "../types/duel.h"

/* the token cards are left out */
GAME_FN(0x57af30, CDECLCALL, uint32_t, Target_DarknessApproaches, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);
    uint32_t id = spot->card.id;
    if (place >= PLACE_SPELL) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if ((CALL(Card_Kind, id) & 0xffff) >= KIND_INSECT_MONSTER_TOKEN && (CALL(Card_Kind, id) & 0xffff) <= KIND_SLIME_TOKEN) {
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
