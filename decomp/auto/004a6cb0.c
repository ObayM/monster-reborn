#include "../types/direct_input.h"

/* ready when the COM object exists and every sound buffer could be reloaded */
GAME_FN(0x4a6cb0, THISCALL, uint32_t, DirectSound_IsReady, (DirectSound *self)) {
    if (self->com == 0) {
        return 0;
    }
    return CALL(Sound_ReloadAllLost) != 0;
}
