#include "../decomp.h"

GAME_FN(0x57e220, CDECLCALL, uint32_t, Effect_CanUseInHand, (uint16_t *rec, uint32_t sel, int32_t base)) {
    uint32_t e = sel & 1;
    uint32_t idx = (uint32_t)base + e * 0x350 + e;
    uint32_t *p = (uint32_t *)(ADDR(Player_Hand) + idx * 4);
    uint32_t t;
    uint32_t w2;
    uint32_t v;

    rec[0] = (uint16_t)(*(uint16_t *)p & 0xfff);
    t = (uint32_t)rec[1];
    w2 = (uint32_t)rec[2];
    t = ((t & 0xbfd6) ^ e) | 0x16;
    rec[1] = (uint16_t)t;
    v = *p;
    t = ((((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2) << 5);
    t = ((t ^ w2) & 0x1fe0) ^ w2;
    rec[2] = (uint16_t)t;
    return CALL(Effect_CanUseSet, rec, 0);
}
