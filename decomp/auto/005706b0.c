#include "../decomp.h"

/* sets or clears one of a player's flags, which live in the state word of the place that stands for the player */
GAME_FN(0x5706b0, CDECLCALL, void, Player_SetFlag, (uint32_t player, uint32_t flag, int32_t set)) {
    uint32_t mask = 1u << (flag & 31);
    uint32_t *state = (player & 1)
        ? &GAME_VAR(uint32_t, ADDR(Player_State) + 0xd44)
        : &GAME_VAR(uint32_t, ADDR(Player_State));
    uint32_t word = *state;
    *state = set ? word | mask : word & ~mask;
}
