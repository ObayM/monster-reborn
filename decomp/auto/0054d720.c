#include "../decomp.h"

/* constructs the global surface factory's shared holder: no owner, no flag */
GAME_FN(0x54d720, CDECLCALL, uint32_t, SurfaceFactory_ConstructGlobal, (void)) {
    return CALL(SurfaceFactoryRef_Construct, &Surface_FactoryRef, 0, 0);
}
