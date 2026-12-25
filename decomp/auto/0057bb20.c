#include "../types/duel.h"

/* Monster Recovery targets the owner's own monster, unless a spell can't reach it */
GAME_FN(0x57bb20, CDECLCALL, uint32_t, Target_MonsterRecovery, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;
    uint32_t kind = PLACE_OF(player, place)->card.id;

    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 0;
    if ((uint16_t)CALL(Card_Type, effect->id) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;
    if (player != effect->player)
        return 0;
    if (place >= 5)
        return 0;
    if (kind == 0)
        return 0;
    return PLACE_OF(player, place)->card.owner == effect->player;
}
