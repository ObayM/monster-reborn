#include "../decomp.h"

/* Stops the music and frees the path list. */
GAME_FN(0x5c1280, CDECLCALL, uint32_t, Music_Shutdown, (void)) {
    CALL(Audio_DeleteMusic);
    uint32_t result = Music_Paths;
    if (result != 0) {
        result = CALL(Mem_Free, result);
        Music_Paths = 0;
    }
    Music_IsReady = 0;
    return (result & 0xffffff00) | 1;
}
