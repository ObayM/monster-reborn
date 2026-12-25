#include "../decomp.h"

/* queues an effect among the waiting ones when it may go off */
GAME_FN(0x5ba490, CDECLCALL, uint32_t, Effect_Queue, (uint32_t desc, uint32_t serial, uint32_t value)) {
    if (CALL(Effect_CanQueue, desc, serial, value)) {
        CALL(Chain_Add, 0, desc, serial, value);
        return 1;
    }
    return 0;
}
