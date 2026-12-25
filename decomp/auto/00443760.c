#include "../decomp.h"

/* forwards three arguments to the handler stored at 0x5f3234 if present */
GAME_FN(0x443760, STDCALL, uint32_t, sub_443760, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t g = GAME_VAR(uint32_t, 0x5f3234);
    if (g != 0) {
        return CALL(NetworkMessage_443aa0, g, a, b, c);
    }
    return 0;
}
