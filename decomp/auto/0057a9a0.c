#include "../types/duel.h"

GAME_FN(0x57a9a0, CDECLCALL, uint32_t, Target_TributeToTheDoomed, (const Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if ((int32_t)place >= 5)
        return 0;

    uint32_t targeted = CALL(Place_CanBeTargeted, player, place);
    if (targeted == 0)
        return 0;
    if ((uint16_t)CALL(Card_Type, (targeted & 0xffff0000) | effect->id) == TYPE_SPELL
        && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;

    return PLACE_OF(player, place)->card.id != 0;
}
