#include "../decomp.h"

/* goes on with fading the music, stops it at the end and starts what's waiting */
GAME_FN(0x5c12b0, CDECLCALL, uint8_t, Music_UpdateFade, (void))
{
    uint32_t *music = GAME_VAR(uint32_t *, ADDR(Music_Stream));
    if (music && !(uint8_t)CALL_THIS(FIELD(uint32_t, *music, 0x1c), music) && !Music_FadeFrames) CALL(Audio_StopMusic);
    else if (Music_Queued && !Music_FadeFrames) { CALL(Music_Start, 0xa538bc); Music_Queued = 0; }
    if (!Music_FadeFrames) return 1;
    music = GAME_VAR(uint32_t *, ADDR(Music_Stream));
    if (music) { int32_t volume = CALL_THIS(FIELD(uint32_t, *music, 0x38), music) + Music_FadeStep; volume = volume < -10000 ? -10000 : volume > 0 ? 0 : volume; music = GAME_VAR(uint32_t *, ADDR(Music_Stream)); CALL_THIS(FIELD(uint32_t, *music, 0x34), music, volume); }
    if (!--Music_FadeFrames) CALL(Audio_StopMusic);
    return 1;
}
