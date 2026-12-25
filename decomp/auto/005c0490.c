#include "../decomp.h"

/* True when the effect or music behind a handle is not playing. */
GAME_FN(0x5c0490, CDECLCALL, uint8_t, Audio_IsFinished, (uint32_t handle)) {
    if (Audio_IsReady == 0) {
        return 1;
    }
    uint32_t top = handle & 0xf0000000;
    if (top == 0x10000000) {
        return CALL(Sfx_IsStopped, &handle);
    }
    if (top == 0x20000000) {
        return CALL(Music_IsStopped, &handle);
    }
    return 0;
}
