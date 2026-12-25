#include "../types/duel.h"

/* Destroys the field card of the effect's player when it is the card the effect names. */
GAME_FN(0x58ee30, CDECLCALL, uint32_t, Run_BurningLand, (Effect *effect))
{
    if (effect->negated) return 0;
    if (PLACE_OF(effect->player, effect->place)->card.id != effect->id) return 0;
    return CALL(Field_DestroyBy, effect, 0x04000400u) & 0xffff0000u;
}
