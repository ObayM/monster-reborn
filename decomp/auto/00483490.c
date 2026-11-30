#include "../decomp.h"

/* runs a no-arg initializer, then tail-calls the method at 0x483420 on the global object at 0x5f33fc */
GAME_FN(0x483490, CDECLCALL, uint32_t, sub_483490, (void)) {
    CALL_CDECL(0x5be100);
    return CALL_THIS(0x483420, GAME_VAR(uint32_t, 0x5f33fc));
}
