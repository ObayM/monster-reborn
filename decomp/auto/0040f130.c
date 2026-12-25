#include "../decomp.h"

/* initializes the global cosines table */
GAME_FN(0x40f130, CDECLCALL, uint32_t, Cosines_StaticInit, (void)) {
    return CALL(Cosines_Init, (void *)ADDR(Cosines_State));
}
