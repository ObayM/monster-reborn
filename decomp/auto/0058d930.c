#include "../decomp.h"
#include "../types/duel.h"

/* Sebek's Blessing: its holder gains life points equal to the attack's damage */
GAME_FN(0x58d930, CDECLCALL, uint16_t, Run_SebeksBlessing, (Effect *effect)) {
    uint32_t value = effect->value;

    if (!effect->negated)
        value = CALL(Player_GainLife, effect->player, value & 0xffff);

    return value & 0xffff0000u;
}
