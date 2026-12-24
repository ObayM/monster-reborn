#include "../decomp.h"

/* one-time shutdown hook: sets the initialized flag and invokes the registered cleanup if enabled */
GAME_FN(0x548130, CDECLCALL, void, sub_548130, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa3ee08);
    if ((flag & 2) == 0) {
        flag = (uint8_t)(flag | 2);
        uint8_t enabled = GAME_VAR(uint8_t, 0xa3ee20);
        GAME_VAR(uint8_t, 0xa3ee08) = flag;
        if (enabled != 0) {
            uint32_t obj = GAME_VAR(uint32_t, 0xa3ee24);
            if (obj != 0) {
                uint32_t vtbl = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)vtbl, obj, 1);
            }
        }
    }
}
