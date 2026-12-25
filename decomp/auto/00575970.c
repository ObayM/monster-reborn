#include "../decomp.h"

GAME_FN(0x575970, CDECLCALL, uint32_t, Hand_Discard, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t r = CALL(Card_At, p1, 0xb, p2, p3);
    return CALL(Hand_Remove, p1, p2, r, p3);
}
