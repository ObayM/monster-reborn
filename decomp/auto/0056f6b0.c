#include "../decomp.h"

/* Monster_CalcStats writes its result over this frame, which is scratch by now */
GAME_FN(0x56f6b0, CDECLCALL, uint32_t, Monster_Defense, (uint32_t player, int32_t place)) {
    uint32_t *stats = (uint32_t *)guest_frame();
    CALL(Monster_CalcStats, player, place, stats);
    return stats[2];
}
