#include "../decomp.h"

/* works out a monster's stats as if it were face up, without really turning it up */
GAME_FN(0x5add60, CDECLCALL, void, Monster_CalcStatsTurnedUp, (uint32_t player, int32_t idx, void *out)) {
    volatile uint16_t *flags = (volatile uint16_t *)(ADDR(Place_Flags) + (player & 1) * 0xd44 + idx * 0x90);
    if ((*flags & 2) == 0) {
        *flags = (uint16_t)(*flags | 2);
        CALL(Monster_CalcStats, player, idx, out);
        *flags = (uint16_t)(*flags & 0xfffd);
        return;
    }
    CALL(Monster_CalcStats, player, idx, out);
}
