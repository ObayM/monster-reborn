#include "../decomp.h"

/* one-shot cleanup: marks initialized and invokes the global object's virtual release method when enabled */
GAME_FN(0x4a6a10, CDECLCALL, uint32_t, DirectSound_DestructHolder, (void)) {
    uint8_t flag = DirectSound_HolderExitGuard;

    if ((flag & 1) == 0) {
        DirectSound_HolderExitGuard = (uint8_t)(flag | 1);

        if (DirectSound_Owned != 0) {
            uint32_t obj = DirectSound_Object;
            if (obj != 0) {
                uint32_t vtbl = *(uint32_t *)obj;
                return CALL_THIS(*(uint32_t *)(vtbl + 4), (void *)obj, 1);
            }
        }
    }

    return 1;
}
