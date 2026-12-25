#include "../types/duel.h"

GAME_FN(0x59dc50, CDECLCALL, uint32_t, Effect_IsTarget, (uint16_t *card, uint32_t player, uint32_t place)) {
    if (card == 0) return 0;
    int32_t entry = (int32_t)CALL(Effect_Find, (uint32_t)*card);
    if (entry < 0) return 1;
    uint32_t target_fn = FIELD(uint32_t, (void *)ADDR(Effect_TargetFn), (uint32_t)entry * 0x18);
    if (target_fn == 0) return 1;
    uint32_t spot = TABLE_SPOT(player & 0xff, place & 0xff);
    return CALL_CDECL(target_fn, (uint32_t)card, spot);
}
