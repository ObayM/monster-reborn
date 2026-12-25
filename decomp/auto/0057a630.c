#include "../types/duel.h"

/* whether Blast Juggler can target that monster: weak enough, and not itself */
GAME_FN(0x57a630, CDECLCALL, uint32_t, Target_BlastJuggler, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);

    if (spot->card.id == 0 || !spot->face_up) {
        return 0;
    }
    if ((int32_t)CALL(Monster_Attack, player, place) > 1000) {
        return 0;
    }
    if (CALL(Place_CanBeTargeted, player, place) == 0) {
        return 0;
    }
    if (player == effect->player && place == effect->place) {
        return 0;
    }
    return 1;
}
