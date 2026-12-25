#include "../decomp.h"

/* lazy one-time initialization of a 16-entry vector of objects destroyed by RefString_Tidy */
GAME_FN(0x44b920, CDECLCALL, void, Lan_DestroyNames, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f3250);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f3250) = flags | 1;
        CALL(Array_DestructEach, (uint32_t)0x5f3260, 0x10, 2, AT_RefString_Tidy);
    }
}
