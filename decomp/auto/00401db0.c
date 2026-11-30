#include "../decomp.h"

/* loads a fixed `this` (the global object at 0x5f25a8) and tail-calls its thiscall method at 0x540e20 */
GAME_FN(0x401db0, CDECLCALL, uint32_t, sub_401db0, (void)) {
    return CALL_THIS(0x540e20, (void *)0x5f25a8);
}
