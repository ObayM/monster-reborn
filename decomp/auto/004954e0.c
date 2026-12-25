#include "../decomp.h"

/* thunk: invokes the thiscall function at Lockable_Construct on the global object at Com_Lock */
GAME_FN(0x4954e0, CDECLCALL, uint32_t, Com_ConstructLock, (void)) {
    return CALL(Lockable_Construct, (void *)0x5f34f8);
}
