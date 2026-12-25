#include "../decomp.h"

/* if a53878 is set, shuts down and says so */
GAME_FN(0x5c0340, CDECLCALL, uint8_t, StopIfRunning_5c0340, (void))
{
    if (!GAME_VAR(uint8_t, 0xa53878)) return 0;
    CALL(FadeSounds_5c0610);
    CALL(FadeMusic_5c12b0);
    return 1;
}
