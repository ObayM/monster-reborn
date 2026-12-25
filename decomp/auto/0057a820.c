#include "../types/duel.h"

/* what Dark Hole hits, protection from being chosen doesn't help */
GAME_FN(0x57a820, CDECLCALL, uint32_t, Target_AllMonsters, (const Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (place >= 5)
        return 0;
    if ((uint16_t)CALL(Card_Type, (spot & 0xffff0000) | effect->id) == TYPE_SPELL
        && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;

    return PLACE_OF(player, place)->card.id != 0;
}
