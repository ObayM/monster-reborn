#include "../decomp.h"

/* runs a helper on the game's two critical-section-protected structures */
GAME_FN(0x48ec20, STDCALL, uint32_t, sub_48ec20, (uint32_t param_1)) {
    CALL(CriticalSection_Enter, 0x5f3418u);
    CALL(Map_FindOrInsert_48edd0, 0x5f3438u, (uint8_t *)guest_frame() + 0, param_1);
    return CALL(CriticalSection_Leave, 0x5f3418u);
}
