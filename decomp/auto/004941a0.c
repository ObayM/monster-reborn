#include "../decomp.h"

/* one-time initializer that sets the guard bit, then tail-calls the initializer on the object at 0x5f34c8 */
GAME_FN(0x4941a0, CDECLCALL, void, sub_4941a0, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f34c4);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f34c4) = (uint8_t)(flags | 1);
        CALL(Vector_FreeEntries, (void *)0x5f34c8);
    }
}
