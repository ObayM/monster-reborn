#include "../decomp.h"

/* constructs the global device list, then registers its cleanup */
GAME_FN(0x548080, THISCALL, uint32_t, DeviceVector_StaticInit, (void *self)) {
    CALL(DeviceVector_ConstructGlobal, self);
    return CALL(DeviceVector_AtExit);
}
