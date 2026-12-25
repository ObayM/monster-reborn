#include "../types/duel.h"

GAME_FN(0x58eee0, CDECLCALL, uint16_t, Run_LimiterRemoval, (Effect *effect)) {
    uint32_t result;

    if (effect->negated)
        return 0;

    result = 0;
    for (uint32_t place = 0; place < 5; place++) {
        uint32_t player = effect->player;
        Place *spot = PLACE_OF(player, place);

        result = player;
        if (spot->card.id == 0 || !spot->face_up)
            continue;

        result = CALL(Monster_Race, effect->player, place);
        if ((uint16_t)result == 7) {
            uint32_t attack = CALL(Monster_Attack, effect->player, place);
            result = CALL(Place_AddLinkFrom, effect->player, ((int32_t)attack / 5) | 0x8000,
                          place << 8 | effect->player, LINK_STATS_MARK);
        }
    }
    return result & 0xffff0000;
}
