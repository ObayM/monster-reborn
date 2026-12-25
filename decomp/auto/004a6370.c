#include "../decomp.h"

/* forwards a fixed code pointer (CleanupOnce_4a6380) to the routine at 0x5c387c */
GAME_FN(0x4a6370, CDECLCALL, uint32_t, sub_4a6370, (void)) {
    return CALL(sub_5c387c, AT_CleanupOnce_4a6380);
}
