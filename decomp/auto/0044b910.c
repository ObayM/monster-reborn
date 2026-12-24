#include "../decomp.h"

/* registers the static destructor at 0x44b920 via the runtime atexit helper */
GAME_FN(0x44b910, CDECLCALL, uint32_t, sub_44b910, (void)) {
    return CALL_CDECL(0x5c387c, 0x44b920);
}
