#include "../decomp.h"

GAME_FN(0x5ba860, CDECLCALL, uint32_t, Effect_QueueAlways, (uint32_t packed, uint32_t serial)) {
    return CALL(Chain_Add, 0, packed, serial, 0);
}
