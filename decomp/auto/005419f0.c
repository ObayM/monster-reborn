#include "../decomp.h"

/* copies the path at self+0x14 through Path_StripDir into dst and returns dst */
GAME_FN(0x5419f0, THISCALL, uint32_t, GameFile_GetFileName, (uint8_t *self, uint8_t *dst)) {
    CALL(Path_StripDir, dst, self + 0x14);
    return (uint32_t)dst;
}
