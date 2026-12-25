#include "../decomp.h"

/* Reached when a pure virtual function is called. */
GAME_FN(0x5c3c24, CDECLCALL, uint32_t, Crt_PureCall, (void)) {
    return CALL(Crt_FatalExit, 0x19);
}
