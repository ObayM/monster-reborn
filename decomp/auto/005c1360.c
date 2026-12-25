#include "../types/audio.h"
#include "../types/music_player.h"

/* Keeps the new volume and sets the stream to it, scaled by the track's volume and the audible volume. */
GAME_FN(0x5c1360, CDECLCALL, uint32_t, Audio_SetMusicVolume, (int32_t *new_volume)) {
    int32_t volume = *new_volume;
    Music_Volume = volume;
    void *stream = (void *)Music_Stream;
    if (stream == NULL) {
        return ((uint32_t)volume & 0xffffff00) | 1;
    }
    AudioFile *track = (AudioFile *)Music_Table + ((uint32_t)Music_Current & 0xfffffff);
    int32_t scaled = (int32_t)((uint32_t)track->volume * (uint32_t)volume) / 127;
    int32_t level = (int32_t)((uint32_t)scaled * Music_AudibleVolume) / 127;
    uint32_t methods = FIELD(uint32_t, stream, 0);
    uint32_t decibels = CALL(Audio_VolumeToDecibels, &level);
    uint32_t result = CALL_THIS(FIELD(uint32_t, methods, MUSICPLAYER_SET_VOLUME), Music_Stream, decibels);
    if (result != 0) {
        return result & 0xffffff00;
    }
    return 1;
}
