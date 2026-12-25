#include "../types/duel.h"

GAME_FN(0x582990, CDECLCALL, uint32_t, CanUse_RevivalJam, (Effect *effect)) {
    uint16_t from = effect->from;
    if ((from & 0xfc0) != 0x540) return 0;
    return PLAYER_OF(from)->life > 1000;
}
