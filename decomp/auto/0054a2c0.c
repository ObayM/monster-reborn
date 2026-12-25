#include "../decomp.h"

/* the exit callback for the memory pool lock */
GAME_FN(0x54a2c0, CDECLCALL, uint32_t, Mem_DestroyLock, (void)) {
    return CALL(Lockable_Destruct, &Mem_Lock);
}
