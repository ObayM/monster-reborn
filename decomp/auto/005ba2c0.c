#include "../decomp.h"

GAME_FN(0x5ba2c0, CDECLCALL, uint32_t, Windows_AreIdle, (void)) {
    return CALL(ChainMarks_IsAnimating) == 0;
}
