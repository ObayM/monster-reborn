#include "../types/duel.h"

GAME_FN(0x579c40, CDECLCALL, uint32_t, Target_OpponentsMonster, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;

    if (effect->player == player) return 0;
    if (place >= 5) return 0;

    uint32_t targeted = CALL(Place_CanBeTargeted, player, place);
    if (targeted == 0) return 0;

    uint32_t type = CALL(Card_Type, (targeted & 0xffff0000u) | effect->id);
    if ((uint16_t)type == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0) return 0;

    return PLACE_OF(player, place)->card.id != 0;
}
