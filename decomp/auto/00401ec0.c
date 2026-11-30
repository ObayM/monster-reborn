#include "../decomp.h"

/* registers the cleanup routine at 0x401ed0 to run at process exit */
GAME_FN(0x401ec0, CDECLCALL, uint32_t, sub_401ec0, (void)) {
    return CALL_CDECL(0x5c387c, (uint32_t)0x401ed0);
}
