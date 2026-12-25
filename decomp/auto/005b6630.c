#include "../decomp.h"

/* goes through the plays the computer saves for just before the battle phase */
GAME_FN(0x5b6630, CDECLCALL, uint32_t, Cpu_PlayBeforeBattle, (uint32_t player)) {
    uint8_t *entry = (uint8_t *)ADDR(Cpu_PlayMain);
    while (entry < (uint8_t *)ADDR(Cpu_PlayInBattle)) {
        if (CALL(Cpu_TryPlay, player, entry) != 0) return 1;
        entry += 8;
    }
    return 0;
}
