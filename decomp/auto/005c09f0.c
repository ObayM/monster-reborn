#include "../decomp.h"

/* returns the value of a global */
GAME_FN(0x5c09f0, CDECLCALL, uint32_t, Sfx_GetCount, (void)) {
    return GAME_VAR(uint32_t, ADDR(Sfx_Count));
}
