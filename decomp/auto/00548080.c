#include "../decomp.h"

/* calls DeviceVector_ConstructGlobal on the object in ECX, then tail-calls DeviceVector_AtExit */
GAME_FN(0x548080, THISCALL, uint32_t, DeviceVector_StaticInit, (void *self)) {
    CALL(DeviceVector_ConstructGlobal, self);
    return CALL(DeviceVector_AtExit);
}
