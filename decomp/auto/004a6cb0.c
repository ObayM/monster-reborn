#include "../decomp.h"

/* returns whether the object has a non-null pointer at +4 and the check at Sound_ReloadAllLost succeeds */
GAME_FN(0x4a6cb0, THISCALL, uint32_t, DirectSound_IsReady, (void *self)) {
    if (FIELD(uint32_t, self, 0x04) == 0) {
        return 0;
    }
    return CALL(Sound_ReloadAllLost) != 0;
}
