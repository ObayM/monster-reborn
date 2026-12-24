#include "../decomp.h"

/* registers the routine at 0x54d740 with the game's exit/cleanup handler */
GAME_FN(0x54d730, CDECLCALL, uint32_t, sub_54d730, (void)) {
    return CALL_CDECL(0x5c387c, 0x54d740);
}
