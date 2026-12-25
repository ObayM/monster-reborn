#include "../types/direct_input.h"

/* one-shot cleanup: releases the COM object through its vtable if the holder owns one */
GAME_FN(0x4a6a10, CDECLCALL, uint32_t, DirectSound_DestructHolder, (void)) {
    if (!(DirectSound_HolderExitGuard & 1)) {
        DirectSound_HolderExitGuard |= 1;
        if (DirectSound_Owned != 0) {
            DirectSound *sound = (DirectSound *)(uintptr_t)DirectSound_Object;
            if (sound != 0) {
                return CALL_THIS(*(uint32_t *)(sound->vtbl + 4), sound, 1);
            }
        }
    }
    return 1;
}
