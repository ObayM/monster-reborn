#include "../decomp.h"

/* returns pointer to a sub-block of the 0x460-byte record at index, selected by kind 0xc-0xf; NULL otherwise */
GAME_FN(0x41cf60, CDECLCALL, uint32_t, CardViews_GetPile, (int32_t index, uint32_t kind)) {
    uint32_t base = (uint32_t)index * 0x460 + Duel_CardViews;
    switch (kind) {
    case 0xc: return base + 0x220;
    case 0xd: return base + 0x160;
    case 0xe: return base + 0x2e0;
    case 0xf: return base + 0x3a0;
    default:  return 0;
    }
}
