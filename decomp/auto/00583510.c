#include "../cards.h"

/* Big Shield Gardna, attacked while face down, turns itself over and takes the attack; returns 0 if it did */
GAME_FN(0x583510, CDECLCALL, uint32_t, Effect_GetsPastBigShieldGardna, (Effect *effect, uint32_t player, uint32_t place)) {
    Place *here = PLACE_OF(player, place);
    uint32_t id = here->card.id;

    if (KIND(id) != KIND_BIG_SHIELD_GARDNA) return 1;
    if ((int32_t)place > 4) return 1;
    if (here->face_up) return 1;

    uint32_t serial = Card_Serial(here->card.word);
    if (CALL(Card_IsProhibited, id, serial) != 0) return 1;

    if (!here->defense)
        CALL(Monster_SwitchPositionBy, player, place, 0, 0, id);
    CALL(Place_TurnOverBy, effect, player, place, 0);
    uint32_t shown = CALL(Event_ShowEffect, player, id, place);

    uint32_t what = (shown & 0xffff0000u | effect->from) << 15 | EVENT_NEGATE_PLACE;
    CALL(Event_Post, what, effect->place, 1, 0);
    FIELD(uint8_t, effect, 4) |= 0x0e;
    return 0;
}
