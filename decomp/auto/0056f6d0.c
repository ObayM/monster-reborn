#include "../decomp.h"

GAME_FN(0x56f6d0, CDECLCALL, uint32_t, Monster_Race, (uint32_t player, uint32_t place)) {
    return CALL(Monster_RaceWithout, player, place, 0xffffffff);
}
