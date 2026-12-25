#include "../types/duel.h"

/* Thousand Knives: a monster of the other player that can be targeted, unless it ignores spells */
GAME_FN(0x57b680, CDECLCALL, uint32_t, Target_ThousandKnives, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    int32_t place = (int32_t)((spot >> 8) & 0xff);

    if (place >= 5)
        return 0;
    if (player == effect->player)
        return 0;

    uint32_t can = CALL(Place_CanBeTargeted, player, place);
    if (can == 0)
        return 0;

    uint32_t type = CALL(Card_Type, (can & 0xffff0000u) | effect->id);
    if ((uint16_t)type == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;

    return PLACE_OF(player, place)->card.id != 0;
}
