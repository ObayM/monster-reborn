#include "../types/duel.h"

/* Magical Hats hides a spell or trap of the field in a monster row, tokens can't be hidden */
GAME_FN(0x57bbf0, CDECLCALL, uint32_t, Target_MagicalHats, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;
    uint32_t kind = PLACE_OF(player, place)->card.id;

    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 0;
    if (player != effect->player)
        return 0;
    if (place >= 5)
        return 0;
    if (kind == 0)
        return 0;

    uint32_t card = (uint16_t)CALL(Card_Kind, kind);
    if (card >= 0x780 /* KIND_INSECT_MONSTER_TOKEN */) {
        card = (uint16_t)CALL(Card_Kind, kind);
        if (card <= 0x783 /* KIND_SLIME_TOKEN */)
            return 0;
    }
    return 1;
}
