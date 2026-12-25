#include "../decomp.h"

/* forwards to a thiscall method on the global object at Mem_Lock (tail jump) */
GAME_FN(0x54a2c0, CDECLCALL, uint32_t, Mem_DestroyLock, (void)) {
    return CALL(Lockable_Destruct, (void *)0xa4ee38);
}
