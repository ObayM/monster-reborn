#include "../decomp.h"

GAME_FN(0x56f6b0, CDECLCALL, uint32_t, Monster_Defense, (uint32_t player, int32_t idx)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL(Monster_CalcStats, player, idx, frame);
    return *(uint32_t *)(frame + 8);
}
