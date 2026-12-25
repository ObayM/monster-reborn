#include "../types/duel.h"

/* Skull Lair: the target is a face-up card whose level matches the stored one */
GAME_FN(0x57c1c0, CDECLCALL, uint32_t, Target_SkullLair, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 1;
    uint32_t place = (target >> 8) & 0xff;

    if (place >= 5) return 0;

    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) return 0;
    if (!spot->face_up) return 0;
    if (effect->targets[1] != 0) {
        if ((uint16_t)CALL(Card_Level, spot->card.id) == effect->targets[1]) return 1;
    }
    return 0;
}
