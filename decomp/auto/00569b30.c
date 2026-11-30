#include "../decomp.h"

/* counts field slots of a player (param_1 & 1) whose card matches param_2, passes the flag test, fails FUN_0056b440 and has a 4-bit field below param_3 */
GAME_FN(0x569b30, CDECLCALL, int32_t, sub_569b30_569b30, (uint32_t player, int32_t id, int32_t limit)) {
    int32_t count = 0;
    int i;
    uint8_t *p = (uint8_t *)(0xa56044 + (player & 1) * 0xd44);
    for (i = 6; i != 0; i--, p += 0x90) {
        uint32_t v = *(uint32_t *)p;
        uint32_t idx = v & 0xfff;
        if (idx == 0) continue;
        if ((uint16_t)CALL_CDECL(0x4022e0, idx) != (uint16_t)id) continue;
        {
            uint32_t f = *(uint32_t *)(p + 0x8c);
            uint32_t b = p[6];
            if ((((b >> 1) & ~(f >> 5) & ~(f >> 1)) & 1) == 0) continue;
        }
        v = *(uint32_t *)p;
        if (CALL_CDECL(0x56b440, idx, ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2) != 0) continue;
        if ((int32_t)((p[6] >> 2) & 0xf) < limit) count++;
    }
    return count;
}
