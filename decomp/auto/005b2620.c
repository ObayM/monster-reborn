#include "../types/duel.h"

GAME_FN(0x5b2620, CDECLCALL, uint32_t, Cpu_IsOwnTurn, (uint8_t *p)) {
    uint32_t whose_turn = DUEL.phase.player;
    uint32_t flag = FIELD(uint16_t, p, 2) & 1;
    return whose_turn ^ (flag ^ 1);
}
