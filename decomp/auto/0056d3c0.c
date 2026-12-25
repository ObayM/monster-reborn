#include "../decomp.h"

GAME_FN(0x56d3c0, CDECLCALL, uint32_t, Player_HandIsOpen, (uint32_t idx)) {
    return (GAME_VAR(uint32_t, ADDR(Player_State) + (idx & 1) * 0xd44) >> 3) & 1;
}
