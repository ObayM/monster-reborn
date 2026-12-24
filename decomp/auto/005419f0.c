#include "../decomp.h"

/* copies the path at self+0x14 through Path_StripDir into dst and returns dst */
GAME_FN(0x5419f0, THISCALL, uint32_t, Path_StripDirTo_5419f0, (uint8_t *self, uint8_t *dst)) {
    CALL_CDECL(0x541c30, dst, self + 0x14);
    return (uint32_t)dst;
}
