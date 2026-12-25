#include "../types/duel.h"

/* Part 1 of the card's effect brings out the next form, everything else equips */
GAME_FN(0x586500, CDECLCALL, uint32_t, Run_LevelUp, (Effect *effect, uint32_t arg)) {
    if (effect->part == 1)
        return CALL(Run_SummonNextForm, effect, arg);
    return CALL(Run_Equip, effect, arg);
}
