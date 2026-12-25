#include "../decomp.h"

/* calls two initialization helpers in sequence, tail-calling the second */
GAME_FN(0x558b60, CDECLCALL, uint32_t, WipeNoise_StaticInit, (void)) {
    CALL(WipeNoise_ConstructGlobal);
    return CALL(WipeNoise_AtExit);
}
