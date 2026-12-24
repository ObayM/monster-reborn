#include "../decomp.h"

/* one-shot cleanup: marks initialized and invokes the global object's virtual release method when enabled */
GAME_FN(0x4a6a10, CDECLCALL, uint32_t, sub_4a6a10, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0x5f6d58);

    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f6d58) = (uint8_t)(flag | 1);

        if (GAME_VAR(uint8_t, 0x5f6d60) != 0) {
            uint32_t obj = GAME_VAR(uint32_t, 0x5f6d64);
            if (obj != 0) {
                uint32_t vtbl = *(uint32_t *)obj;
                return CALL_THIS(*(uint32_t *)(vtbl + 4), (void *)obj, 1);
            }
        }
    }

    return 1;
}
