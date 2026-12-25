#include "../decomp.h"

GAME_FN(0x5ba860, CDECLCALL, uint32_t, Effect_QueueAlways, (uint32_t a, uint32_t b)) {
    return CALL(Chain_Add, 0, a, b, 0);
}
