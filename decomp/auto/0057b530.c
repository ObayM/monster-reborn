#include "../types/duel.h"

/* a spell or trap card that isn't the one using this effect */
GAME_FN(0x57b530, CDECLCALL, uint32_t, Target_OtherSpellOrTrap, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;

    if (place < 5 || place > 10) return 0;
    if (PLACE_OF(player, place)->card.id == 0) return 0;
    if (player != effect->player) return 1;
    if (place != effect->place) return 1;

    return 0;
}
