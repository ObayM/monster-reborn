#include "../types/music_player.h"

/* starts fading the music out over *frames frames, unless such a fade is already running; always returns 1 */
GAME_FN(0x5c1960, CDECLCALL, uint8_t, Music_StartFade, (int32_t *frames)) {
    int32_t count = *frames;
    uint32_t *player = (uint32_t *)Music_Stream;
    int32_t volume;

    if (player == NULL) return 1;
    if ((uint8_t)VCALL(player, MUSICPLAYER_IS_PLAYING) == 0) return 1;
    {
        uint32_t fade = Music_FadeFrames;
        if (fade != 0 && fade < (uint32_t)(count + 1)) return 1;
    }
    if (count < 5) count = 5;
    player = (uint32_t *)Music_Stream;
    if (player == NULL) {
        volume = 0;
    } else {
        volume = (int32_t)VCALL(player, MUSICPLAYER_GET_VOLUME);
        if (volume <= -5000) {
            CALL(Audio_StopMusic);
            return 1;
        }
    }
    Music_FadeFrames = count + 1;
    Music_FadeStep = (-5000 - volume) / count;
    return 1;
}
