#include "../decomp.h"

/* forwarder that invokes FUN_0054da70 on the global object at Surface_FactoryRef with two zero arguments */
GAME_FN(0x54d720, CDECLCALL, uint32_t, SurfaceFactory_ConstructGlobal, (void)) {
    return CALL(SurfaceFactoryRef_Construct, (void *)0xa52ea0, 0, 0);
}
