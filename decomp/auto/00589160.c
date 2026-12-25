#include "../cards.h"

/* the monsters Monster Reborn brought back go to the graveyard */
GAME_FN(0x589160, CDECLCALL, uint16_t, Run_CallOfTheDark, (Effect *effect)) {
    if (effect->negated || PLACE_OF(effect->player, effect->place)->card.id != effect->id) return 0;
    for (uint32_t n = 0; n < 2; n++) {
        uint32_t player = TURN_OF ^ n;
        for (uint32_t place = 0; place < 5; place++)
            if (CALL(Place_HasMark, player, place, 0x3f0))
                CALL(Place_SendToGraveBy, effect, player, place);
    }
    return 0;
}
