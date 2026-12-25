#include "../types/duel.h"

/* the Petit Moth to give up, if its cocoon is old enough */
GAME_FN(0x579a00, CDECLCALL, uint32_t, Target_GreatMoth, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    Place *moth = PLACE_OF(player, place);

    uint32_t target_id = moth->card.id;
    if (target_id == 0) return 0;
    if (CALL(Place_CanTribute, effect->player, player, place) == 0) return 0;

    int32_t level;
    switch (CALL(Card_Kind, effect->id) & 0xffff) {
    case KIND_SCARY_MOTH:
        level = 1;
        break;
    case KIND_GREAT_MOTH:
        level = 3;
        break;
    case KIND_PERFECTLY_ULTIMATE_GREAT_MOTH:
        level = 5;
        break;
    default:
        return 0;
    }

    if ((CALL(Card_Kind, target_id) & 0xffff) != KIND_PETIT_MOTH) return 0;
    if (moth->link_count == 0) return 0;

    for (int32_t i = 0; i < (int32_t)moth->link_count; i++) {
        if (moth->links[i].type != LINK_EQUIP) continue;
        uint16_t from = moth->link_from[i];
        Place *cocoon = PLACE_OF(from & 1, (from >> 8) & 0xff);
        if ((CALL(Card_Kind, cocoon->card.id) & 0xffff) != KIND_COCOON_OF_EVOLUTION) continue;
        if (cocoon->turns <= level) continue;
        if (CALL(Field_CountFreeZones, effect->player) != 0) return 1;
        if (effect->player == player && CALL(Zone_IsUsable, player, place) != 0) return 1;
    }
    return 0;
}
