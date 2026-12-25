#include "../decomp.h"

GAME_FN(0x5ba490, CDECLCALL, uint32_t, Effect_Queue, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t r = CALL(Effect_CanQueue, p1, p2, p3);
    if (r != 0) {
        CALL(Chain_Add, 0, p1, p2, p3);
        return 1;
    }
    return 0;
}
