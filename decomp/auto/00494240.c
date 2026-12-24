#include "../decomp.h"

/* initializes the singleton at 0x5f34a8 once */
GAME_FN(0x494240, CDECLCALL, void, sub_494240, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f34a0);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f34a0) = (uint8_t)(flags | 1);
        CALL_THIS(0x496650, (void *)0x5f34a8);
    }
}
