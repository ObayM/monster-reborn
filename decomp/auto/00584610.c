#include "../types/duel.h"

/* Either run the equip, or, as an effect of its own, put the card from the graveyard on top of the deck */
GAME_FN(0x584610, CDECLCALL, uint32_t, Run_EquipOrToDeckTop, (Effect *effect, uint32_t step)) {
    if (effect->part != 2)
        return CALL(Run_Equip, effect, step);

    return CALL(Grave_ToDeck, effect->player, effect->serial, 1) & 0xffff0000u;
}
