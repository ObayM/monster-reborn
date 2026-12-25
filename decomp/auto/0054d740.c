#include "../decomp.h"

/* destroys the global surface factory once, guarded by a flag byte */
GAME_FN(0x54d740, THISCALL, uint8_t, SurfaceFactory_StaticDestruct, (void *self)) {
    uint8_t *done = &GAME_VAR(uint8_t, 0xa52e98);
    if (*done & 1) {
        return 1;
    }
    *done |= 1;
    return (uint8_t)CALL(SurfaceFactoryRef_Destruct, &Surface_FactoryRef);
}
