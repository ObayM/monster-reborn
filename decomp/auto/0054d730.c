#include "../decomp.h"

/* registers the routine at 0x54d740 with the game's exit/cleanup handler */
GAME_FN(0x54d730, CDECLCALL, void, sub_54d730, (void)) {
    CALL_CDECL(0x5c387c, 0x54d740);
}
