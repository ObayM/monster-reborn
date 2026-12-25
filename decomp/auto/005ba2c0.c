#include "../decomp.h"

GAME_FN(0x5ba2c0, CDECLCALL, uint32_t, Windows_AreIdle, (void)) {
    uint32_t r = CALL(ChainMarks_IsAnimating);
    return (r == 0) ? 1 : 0;
}
