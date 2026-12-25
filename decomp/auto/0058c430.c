#include "../types/duel.h"

/* the card Prohibition names may not be used while Prohibition lies on the table */
GAME_FN(0x58c430, CDECLCALL, uint16_t, Run_Prohibition, (Effect *effect)) {
    if (!effect->negated && PLACE_OF(effect->player, effect->place)->card.id == effect->id)
        CALL(Field_RunProhibition, effect->player, effect->place);
    return 0;
}
