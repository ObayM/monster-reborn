#include "../decomp.h"

/* tail-calls a method on the global object at 0x5f2fb0 */
GAME_FN(0x40f130, CDECLCALL, uint32_t, Cosines_StaticInit, (void)) {
    return CALL(Cosines_Init, (void *)0x5f2fb0);
}
