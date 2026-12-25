#include "../decomp.h"

/* runs one setup step, then tail-calls the next routine */
GAME_FN(0x55dd80, CDECLCALL, uint32_t, SoundSet_StaticInit, (void)) {
    CALL(SoundSet_ConstructGlobal);
    return CALL(SoundSet_AtExit);
}
