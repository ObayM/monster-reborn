#include "../types/duel.h"

/* whether Stop Defense can target that monster of the other player */
GAME_FN(0x57a570, CDECLCALL, uint32_t, Target_StopDefense, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot;
    uint32_t targeted;

    if (place >= 5) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    spot = PLACE_OF(player, place);
    if (spot->card.id == 0) {
        return 0;
    }
    targeted = CALL(Place_CanBeTargeted, player, place);
    if (targeted == 0) {
        return 0;
    }
    if ((CALL(Card_Type, (targeted & 0xffff0000) | effect->id) & 0xffff) == TYPE_SPELL
            && CALL(Monster_IgnoresSpells, player, place) != 0) {
        return 0;
    }
    return spot->defense;
}
