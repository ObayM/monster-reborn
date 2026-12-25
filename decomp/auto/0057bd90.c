#include "../types/duel.h"

/* Matter Transporter's target: a monster of the player using the card, unless spells don't reach it */
GAME_FN(0x57bd90, CDECLCALL, uint32_t, Target_MatterTransporter, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t id = PLACE_OF(player, place)->card.id;

    if (CALL(Place_CanBeTargeted, player, place) == 0) {
        return 0;
    }
    if ((uint16_t)CALL(Card_Type, effect->id) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0) {
        return 0;
    }
    if (player != effect->player) {
        return 0;
    }
    if ((int32_t)place >= 5) {
        return 0;
    }
    return id != 0;
}
