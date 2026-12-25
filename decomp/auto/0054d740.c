#include "../decomp.h"

/* one-time initializer: sets bit 0 of the flag byte and, the first time, tail-calls SurfaceFactoryRef_Destruct with this=Surface_FactoryRef */
GAME_FN(0x54d740, THISCALL, uint8_t, SurfaceFactory_StaticDestruct, (void *self)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa52e98);
    if ((cl & 1) != 0) {
        return 1;
    }
    GAME_VAR(uint8_t, 0xa52e98) = cl | 1;
    return (uint8_t)CALL(SurfaceFactoryRef_Destruct, (void *)0xa52ea0);
}
