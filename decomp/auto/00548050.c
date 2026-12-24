#include "../decomp.h"

/* marks global state once and registers a callback/function pointer */
GAME_FN(0x548050, CDECLCALL, uint32_t, sub_548050_548050, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = flags | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
