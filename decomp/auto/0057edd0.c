#include "../decomp.h"

/* builds a 0x14-byte request record from (side, index, value) and passes it to Effect_CanUseSet */
GAME_FN(0x57edd0, CDECLCALL, uint32_t, sub_57edd0, (uint32_t p1, int32_t p2, uint32_t p3)) {
    uint16_t rec[10];
    uint32_t a = p1 & 1;
    uint32_t v;
    uint32_t t;
    int i;
    rec[0] = (uint16_t)p3;
    for (i = 3; i < 10; i++) rec[i] = 0;
    rec[1] = (uint16_t)(0x16 | a);
    v = GAME_VAR(uint32_t, Player_Hand + ((uint32_t)p2 + a * 0x351) * 4);
    t = (((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2) << 5;
    rec[2] = (uint16_t)(t & 0x1fe0);
    return CALL(Effect_CanUseSet, (uint32_t)rec, 0);
}
