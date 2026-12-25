#include "../decomp.h"

/* registers the routine at InitOnce_54d740 with the game's exit/cleanup handler */
GAME_FN(0x54d730, CDECLCALL, uint32_t, sub_54d730, (void)) {
    return CALL(sub_5c387c, AT_InitOnce_54d740);
}
