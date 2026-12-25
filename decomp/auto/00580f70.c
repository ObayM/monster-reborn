#include "../types/duel.h"

/* Negates a tribute summon, counting the tributes without the card being summoned */
GAME_FN(0x580f70, CDECLCALL, int32_t, CanUse_HornOfHeaven, (Effect *effect, uint32_t cause, uint32_t answered)) {
    (void)cause;
    if (answered != 0)
        return 0;
    if (effect->index < 0x20 || effect->index > 0x22)
        return 0;
    uint16_t spot = (uint16_t)effect->value;
    uint32_t player = spot >> 8 & 1;
    uint32_t place = spot >> 9 & 0xf;
    if (place > PLACE_FIELD)
        return 0;
    if (PLACE_OF(player, place)->card.id == 0)
        return 0;
    return CALL(Field_CountTributes, effect->player, TABLE_SPOT(player, place)) != 0;
}
