#include "../decomp.h"

/* lazy one-time initialization of a 16-entry vector of objects destroyed by RefStr_Release */
GAME_FN(0x44b920, CDECLCALL, void, sub_44b920, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f3250);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f3250) = flags | 1;
        CALL(VectorDtorIterator_5c3c2d, (uint32_t)0x5f3260, 0x10, 2, AT_RefStr_Release);
    }
}
