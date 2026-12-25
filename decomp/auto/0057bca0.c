#include "../types/duel.h"

/* Shift: the attack may be turned on another monster the attacker can fight */
GAME_FN(0x57bca0, CDECLCALL, uint32_t, Target_Shift, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;

    if (place > 4)
        return 0;
    if (effect->player != player)
        return 0;
    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 0;
    if ((uint16_t)spot == (uint16_t)(effect->value >> 16))
        return 0;
    return CALL(Monster_CanFight, effect->value & 0xff, effect->value >> 8 & 0xff, effect->value >> 16 & 0xff, effect->value >> 24 & 0xff);
}
