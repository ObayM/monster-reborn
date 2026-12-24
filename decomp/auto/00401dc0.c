#include "../decomp.h"

/* static initializer: registers 0x401dd0 as an atexit/onexit callback */
GAME_FN(0x401dc0, CDECLCALL, uint32_t, sub_401dc0, (void)) {
    return CALL_CDECL(0x5c387c, 0x401dd0);
}
