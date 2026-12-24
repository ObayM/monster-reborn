#include "../decomp.h"

/* registers the handler/label at 0x48e960 with the runtime routine at 0x5c387c */
GAME_FN(0x48e950, CDECLCALL, uint32_t, sub_48e950, (void)) {
    return CALL_CDECL(0x5c387c, 0x48e960);
}
