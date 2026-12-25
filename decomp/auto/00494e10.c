#include "../types/music_player.h"

/* stores the volume and passes it on to the Music object */
GAME_FN(0x494e10, THISCALL, uint32_t, MusicPlayer_SetVolume, (MusicPlayer *player, uint32_t volume)) {
    player->volume = volume;
    return VCALL(player->music.ptr, 0x20, volume);
}
