#include "../types/std.h"

/* goes on with fading the music, stops it at the end and starts what's waiting */
GAME_FN(0x5c12b0, CDECLCALL, uint8_t, Music_UpdateFade, (void))
{
    void *music = (void *)Music_Stream;
    if (music && !(uint8_t)VCALL(music, 0x1c) && !Music_FadeFrames) {
        CALL(Audio_StopMusic);
    } else if (Music_Queued && !Music_FadeFrames) {
        CALL(Music_Start, &Music_Queued);
        Music_Queued = 0;
    }
    if (!Music_FadeFrames) {
        return 1;
    }
    music = (void *)Music_Stream;
    if (music) {
        int32_t volume = (int32_t)(VCALL(music, 0x38) + Music_FadeStep);
        if (volume < -10000) {
            volume = -10000;
        } else if (volume > 0) {
            volume = 0;
        }
        music = (void *)Music_Stream;
        VCALL(music, 0x34, volume);
    }
    if (!--Music_FadeFrames) {
        CALL(Audio_StopMusic);
    }
    return 1;
}
