#include "../decomp.h"

/* goes through the plays the computer saves for the battle phase itself */
GAME_FN(0x5b6660, CDECLCALL, uint32_t, Cpu_PlayLimiterRemoval, (uint32_t player)) {
    uint8_t *entry = (uint8_t *)ADDR(Cpu_PlayInBattle);
    while (entry < (uint8_t *)ADDR(Cpu_MonsterEffects)) {
        if (CALL(Cpu_TryPlay, player, entry) != 0) return 1;
        entry += 8;
    }
    return 0;
}
