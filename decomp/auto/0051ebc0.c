#include "../decomp.h"

/* thunk that invokes the method at Cosines_Init on the global object at 0x5f6d90 */
GAME_FN(0x51ebc0, CDECLCALL, uint32_t, sub_51ebc0, (void)) {
    return CALL(Cosines_Init, (void *)0x5f6d90);
}
