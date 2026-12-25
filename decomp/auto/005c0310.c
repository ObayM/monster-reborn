#include "../types/sound.h"

/* releases the global spare Sound (deleting destructor), runs two cleanup calls, clears the flag byte */
GAME_FN(0x5c0310, CDECLCALL, uint8_t, Audio_Shutdown, (void)) {
    Sound *sound = GAME_VAR(Sound *, ADDR(Audio_SpareSound));
    if (sound != NULL) {
        VCALL(sound, SOUND_DELETE, 1);
        GAME_VAR(Sound *, ADDR(Audio_SpareSound)) = NULL;
    }
    CALL(Sfx_Shutdown);
    CALL(Music_Shutdown);
    Audio_IsReady = 0;
    return 1;
}
