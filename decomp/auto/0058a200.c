#include "../types/duel.h"

/* Gift of the Mystical Elf: gain 300 life points for every monster on the field */
GAME_FN(0x58a200, CDECLCALL, uint16_t, Run_GiftOfTheMysticalElf, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t count = CALL(Field_CountMonsters, 1u);
    count += CALL(Field_CountMonsters, 0u);

    if ((int32_t)count > 0)
        CALL(Player_GainLife, effect->player, count * 300u);

    return 0;
}
