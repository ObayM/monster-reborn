#include "../decomp.h"

/* constructs the global surface factory and puts its cleanup on the exit list */
GAME_FN(0x54d710, CDECLCALL, uint32_t, SurfaceFactory_StaticInit, (void)) {
    CALL(SurfaceFactory_ConstructGlobal);
    return CALL(SurfaceFactory_AtExit);
}
