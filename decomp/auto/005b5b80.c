#include "../decomp.h"

/* Warrior Elimination and the like */
GAME_FN(0x5b5b80, CDECLCALL, int32_t, Cpu_WantsRaceKiller, (uint16_t *card)) {
    uint32_t sel = ((uint8_t *)card)[2] & 1u;
    int32_t found = (int32_t)CALL(Effect_CountTargetsOf, card, sel);
    return found == 0;
}
