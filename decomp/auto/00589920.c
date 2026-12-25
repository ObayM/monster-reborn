#include "../types/duel.h"

/* Upstart Goblin: its player draws a card, the other one gains 1000 life points */
GAME_FN(0x589920, CDECLCALL, uint16_t, Run_UpstartGoblin, (Effect *effect)) {
    if (effect->negated)
        return 0;
    if (Ask_RunStep != 0x80)
        return 0;

    CALL(Player_Draw, effect->player, 1u);
    CALL(Player_GainLife, 1u - effect->player, 1000u);
    return 0x7f;
}
