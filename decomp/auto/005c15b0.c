#include "../decomp.h"

/* returns the global at Music_Count */
GAME_FN(0x5c15b0, CDECLCALL, uint32_t, Music_GetTrackCount, (void)) {
    return GAME_VAR(uint32_t, ADDR(Music_Count));
}
