#include "../types/duel.h"

/* Bait Doll targets a face-down spell or trap other than the effect's own card */
GAME_FN(0x57c310, CDECLCALL, uint32_t, Target_BaitDoll, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;

    if (place < 5 || place >= 10) return 0;

    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) return 0;
    if (spot->face_up) return 0;
    if (CALL(Card_IsMonster, spot->card.id) != 0) return 0;
    if (player != effect->player) return 1;
    return place != effect->place;
}
