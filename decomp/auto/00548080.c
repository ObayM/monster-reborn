#include "../decomp.h"

/* calls sub_548090 on the object in ECX, then tail-calls 0x5480b0 */
GAME_FN(0x548080, THISCALL, uint32_t, sub_548080, (void *self)) {
    CALL_THIS(0x548090, self);
    return CALL_CDECL(0x5480b0);
}
