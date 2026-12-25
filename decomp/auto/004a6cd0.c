#include "../decomp.h"

/* if the event code is 0x1c and its argument is nonzero, check the owning object */
GAME_FN(0x4a6cd0, THISCALL, uint32_t, DirectSound_OnMessage, (void *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    if (a2 == 0x1c && a3 != 0)
        CALL(DirectSound_IsReady, self);
    return 0;
}
