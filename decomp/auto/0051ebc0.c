#include "../decomp.h"

/* thunk that invokes the method at Cosines_Init on the global object at Polygon_Cosines */
GAME_FN(0x51ebc0, CDECLCALL, uint32_t, Polygon_InitCosines, (void)) {
    return CALL(Cosines_Init, (void *)0x5f6d90);
}
