#include "../decomp.h"

/* Lazily initializes a global flag and invokes a callback with a function pointer. */
GAME_FN(0x549fd0, CDECLCALL, uint32_t, OwnedArray_StaticInit1, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
