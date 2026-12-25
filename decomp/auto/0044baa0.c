#include "../decomp.h"

/* from the replay, or this program's own */
GAME_FN(0x44baa0, CDECLCALL, uint32_t, Duel_GetVersion, (void)) {
    return GAME_VAR(uint32_t, Duel_Version);
}
