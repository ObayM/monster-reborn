#include "../decomp.h"

/* calls SurfaceFactory_ConstructGlobal, then tail-calls SurfaceFactory_AtExit */
GAME_FN(0x54d710, CDECLCALL, uint32_t, SurfaceFactory_StaticInit, (void)) {
    CALL(SurfaceFactory_ConstructGlobal);
    return CALL(SurfaceFactory_AtExit);
}
