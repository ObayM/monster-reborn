#include "../decomp.h"

GAME_FN(0x59dbe0, CDECLCALL, int32_t, Effect_Find, (uint32_t idx)) {
    uint16_t id = (uint16_t)CALL(Card_Kind, idx);
    uint16_t cur = GAME_VAR(uint16_t, 0x5ee560);
    int32_t lo = 0;
    int32_t hi = 0x1ba;
    int32_t mid = 0xdd;
    for (;;) {
        if (id == cur) return mid;
        if (lo == hi) return -1;
        if (id > cur) lo = mid;
        if (id < cur) hi = mid;
        if ((hi + lo) / 2 == mid) lo = hi;
        mid = (hi + lo) / 2;
        cur = *(uint16_t *)(ADDR(Effect_Kind) + mid * 0x18);
    }
}
