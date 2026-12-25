#include "../types/duel.h"

/* Gift of Mystical Elf, with three or more monsters on the table and a Rapid-Fire Magician of ours */
GAME_FN(0x5b2110, CDECLCALL, uint32_t, Cpu_WantsGiftOfMysticalElf, (Effect *effect)) {
    uint32_t theirs = CALL(Field_CountMonstersIf, effect->player ^ 1, 0, 0);
    uint32_t ours = CALL(Field_CountMonstersIf, effect->player, 0, 0);
    if ((int32_t)(theirs + ours) > 2) return CALL(Cpu_CheckRapidFireMagician, effect->player);
    return 0;
}
