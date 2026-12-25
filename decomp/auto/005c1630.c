#include "../types/audio.h"
#include "../types/music.h"
#include "../types/music_player.h"
#include "../pictures.h"

/* opens the music *what (AUDIO_MUSIC plus its number) and starts it; 0 when that failed */
GAME_FN(0x5c1630, CDECLCALL, uint8_t, Music_Start, (uint32_t *what)) {
    uint32_t index = *what;
    if ((index & AUDIO_KIND_MASK) != AUDIO_MUSIC) {
        return 0;
    }
    index &= 0xfffffff;
    if (index > CALL(Music_GetTrackCount)) {
        return 0;
    }
    AudioFile *track = (AudioFile *)Music_Table + index;

    MusicPlayer *player = (MusicPlayer *)CALL(Mem_Alloc, 0x50);
    if (player) {
        player->vtbl = ADDR(MovieBase_Vtable);
        OwnedPtr *music = &player->music;
        music->owns = 0;
        music->ptr = NULL;
        SharedRef *factory = &player->factory;
        *factory = (SharedRef){ ADDR(AudioFactoryRef_Vtable), NULL, NULL, NULL };
        player->name.alloc = (uint8_t)(uintptr_t)what;
        CALL(String_Tidy, &player->name, 0);
        player->data.obj = NULL;
        player->data.vtbl = ADDR(MusicDataRef_Vtable);
        player->data.prev = NULL;
        player->data.next = NULL;
        player->vtbl = ADDR(MusicPlayer_Vtable);
        uint32_t made = CALL(Music_Create);
        if (music->owns) {
            uint32_t old = CALL(OwnedPtr_Detach, music);
            if (old) {
                CALL_THIS(VIRTUAL(old, MUSIC_DELETE), old, 1);
            }
        } else {
            music->ptr = NULL;
        }
        if (made) {
            music->ptr = (void *)made;
            music->owns = 1;
        }
        player->looping = 0;
        CALL_THIS(VIRTUAL(factory, 4), factory);
        uint32_t *reader = (uint32_t *)CALL(Mem_Alloc, 4);
        if (reader) {
            *reader = ADDR(AudioReaderFactory_Vtable);
        }
        factory->obj = reader;
        factory->next = factory->prev = factory;
        SharedRef *copy = (SharedRef *)(guest_frame() - 16);   /* passed by value */
        *copy = (SharedRef){ ADDR(AudioFactoryRef_Vtable), factory->obj, factory, factory };
        factory->next = factory->prev = copy;
        guest_shift(-16);
        uint32_t to = CALL(SharedRef_GetObject, music);
        guest_shift(16);
        CALL_THIS(VIRTUAL(to, MUSIC_SET_FACTORY), to, copy->vtbl, copy->obj, copy->next, copy->prev);
        player->playing = 0;
        player->paused = 0;
        player->paused_at = 0;
        player->volume = 0;
    }
    Music_Stream = (uint32_t)player;
    if (!player || CALL_THIS(VIRTUAL(player, MUSICPLAYER_OPEN), player, (index << 8) + Music_Paths)
        || CALL_THIS(VIRTUAL(Music_Stream, MUSICPLAYER_SET_LOOPING), Music_Stream, (uint8_t)track->loops)) {
        goto failed;
    }
    Music_Current = (Music *)(*what);
    Music_Group = track->group;
    Music_FadeFrames = 0;
    CALL_THIS(VIRTUAL(Music_Stream, MUSICPLAYER_SET_VOLUME), Music_Stream, -10000);
    if (CALL_THIS(VIRTUAL(Music_Stream, MUSICPLAYER_PLAY), Music_Stream)) {
        goto failed;
    }
    int volume = (int)((uint32_t)track->volume * Music_Volume) / 127;
    volume = (int)((uint32_t)volume * Music_AudibleVolume) / 127;
    uint32_t methods = FIELD(uint32_t, Music_Stream, 0);
    uint32_t decibels = CALL(Audio_VolumeToDecibels, &volume);
    if (!CALL_THIS(FIELD(uint32_t, methods, MUSICPLAYER_SET_VOLUME), Music_Stream, decibels)) {
        return 1;
    }
failed:
    CALL(Audio_StopMusic);
    return 0;
}
