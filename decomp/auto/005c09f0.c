#include "../decomp.h"

/* the number of effects in the table */
GAME_FN(0x5c09f0, CDECLCALL, uint32_t, Sfx_GetCount, (void)) {
    return Sfx_Count;
}
