#include "../decomp.h"

/* reads the uint32_t at *pos, then advances *pos by 4 */
GAME_FN(0x5c8475, CDECLCALL, uint32_t, Args_GetU32, (uint32_t *pos)) {
    *pos += 4;
    return *(uint32_t *)(*pos - 4);
}
