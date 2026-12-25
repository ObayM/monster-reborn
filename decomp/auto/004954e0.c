#include "../decomp.h"

/* constructs the global lock */
GAME_FN(0x4954e0, CDECLCALL, uint32_t, Com_ConstructLock, (void)) {
    return CALL(Lockable_Construct, &Com_Lock);
}
