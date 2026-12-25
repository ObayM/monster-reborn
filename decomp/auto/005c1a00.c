#include "../pictures.h"

/* resets the music state globals and deletes the global player object */
GAME_FN(0x5c1a00, CDECLCALL, uint32_t, Audio_DeleteMusic, (void)) {
    void *player = (void *)Music_Stream;
    Music_Current = NULL;
    Music_FadeFrames = 0;
    Music_FadeStep = 0;
    if (player) {
        CALL_THIS(VIRTUAL(player, 0), player, 1);
        Music_Stream = 0;
    }
    return 1;
}
