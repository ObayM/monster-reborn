#include "../types/music_player.h"
#include "../pictures.h"

/* stops the global music player and deletes it; returns true */
GAME_FN(0x5c19e0, CDECLCALL, uint8_t, Audio_StopMusic, (void)) {
    if (Music_Stream != 0) CALL_THIS(VIRTUAL(Music_Stream, MUSICPLAYER_STOP), Music_Stream);
    CALL(Audio_DeleteMusic);
    return 1;
}
