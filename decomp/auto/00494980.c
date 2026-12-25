#include "../types/music_player.h"

/* plays the file: resumes a paused player, restarts a playing one */
GAME_FN(0x494980, THISCALL, uint32_t, MusicPlayer_Play, (MusicPlayer *player)) {
    const uint8_t *blank = (const uint8_t *)ADDR(String_Blank);
    uint32_t blank_length = 0;
    while (blank[blank_length]) blank_length++;

    uint32_t name_length = player->name.length;
    uint32_t compare_length = name_length < blank_length ? name_length : blank_length;
    const uint8_t *name = (const uint8_t *)player->name.text;
    int different = 0;
    uint32_t i;
    for (i = 0; i < compare_length; i++) {
        if (name[i] != blank[i]) {
            different = 1;
            break;
        }
    }
    if (!((different != 0 || name_length != blank_length) && player->name.length != 0)) return 2;

    if ((uint8_t)VCALL(player, MUSICPLAYER_IS_PAUSED)) return VCALL(player, MUSICPLAYER_RESUME);
    if ((uint8_t)VCALL(player, MUSICPLAYER_IS_PLAYING)) VCALL(player, MUSICPLAYER_STOP);

    uint32_t duration = VCALL(player, MUSICPLAYER_GET_DURATION);
    uint32_t position = VCALL(player, MUSICPLAYER_GET_POSITION);
    if (position == duration) VCALL(player->music.ptr, 0x3c, 0);

    player->playing = (uint8_t)VCALL(player->music.ptr, 0x04);
    VCALL(player->music.ptr, 0x20, player->volume);
    player->paused = 0;
    player->paused_at = 0;
    return player->playing == 0;
}
