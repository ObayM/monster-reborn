#include "../decomp.h"

GAME_FN(0x59dbe0, CDECLCALL, int32_t, Effect_Find, (uint32_t card_id)) {
    uint16_t kind = (uint16_t)CALL(Card_Kind, card_id);
    uint16_t mid_kind = Effect_MiddleKind;
    int32_t lo = 0;
    int32_t hi = 0x1ba;
    int32_t mid = 0xdd;
    for (;;) {
        if (kind == mid_kind) return mid;
        if (lo == hi) return -1;
        if (kind > mid_kind) lo = mid;
        if (kind < mid_kind) hi = mid;
        if ((hi + lo) / 2 == mid) lo = hi;
        mid = (hi + lo) / 2;
        mid_kind = FIELD(uint16_t, (void *)ADDR(Effect_Kind), mid * 0x18);
    }
}
