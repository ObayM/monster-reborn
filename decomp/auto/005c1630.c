#include "../pictures.h"

/* opens the music *what (0x20000000 plus its number) and starts it; 0 when that failed */
#define MUSIC Music_Stream
struct ref { uint32_t vt, held; struct ref *prev, *next; };
GAME_FN(0x5c1630, CDECLCALL, uint8_t, Music_Start, (uint32_t *what))
{
    uint32_t n = *what;
    if ((n & 0xf0000000) != 0x20000000) return 0;
    n &= 0xfffffff;
    if (n > CALL(Music_GetTrackCount)) return 0;
    uint8_t *entry = (uint8_t *)ADDR(Music_Table) + n * 16, *o = (uint8_t *)CALL(Mem_Alloc, 0x50);
    if (o) {
        FIELD(uint32_t, o, 0) = ADDR(MovieBase_Vtable);
        uint8_t *stream = o + 4;
        stream[0] = 0;
        FIELD(uint32_t, stream, 4) = 0;
        struct ref *file = (struct ref *)(o + 0xc);
        *file = (struct ref){ ADDR(AudioFactoryRef_Vtable), 0, 0, 0 };
        o[0x1c] = (uint8_t)(uintptr_t)what;
        CALL(String_Tidy, o + 0x1c, 0);
        FIELD(uint32_t, o, 0x44) = 0;
        FIELD(uint32_t, o, 0x40) = ADDR(MusicDataRef_Vtable);
        FIELD(uint32_t, o, 0x4c) = 0;
        FIELD(uint32_t, o, 0x48) = 0;
        FIELD(uint32_t, o, 0) = ADDR(MusicPlayer_Vtable);
        uint32_t made = CALL(Music_Create);
        if (stream[0]) {
            uint32_t old = CALL(OwnedPtr_Detach, stream);
            if (old) CALL_THIS(VIRTUAL(old, 0x2c), old, 1);
        } else FIELD(uint32_t, stream, 4) = 0;
        if (made) { FIELD(uint32_t, stream, 4) = made; stream[0] = 1; }
        o[0x2c] = 0;
        CALL_THIS(VIRTUAL(file, 4), file);
        uint32_t *reader = (uint32_t *)CALL(Mem_Alloc, 4);
        if (reader) *reader = ADDR(AudioReaderFactory_Vtable);
        file->held = (uint32_t)(uintptr_t)reader;
        file->prev = file->next = file;
        struct ref *copy = (struct ref *)(guest_frame() - 16);   /* passed by value */
        *copy = (struct ref){ ADDR(AudioFactoryRef_Vtable), file->held, file, file };
        file->prev = file->next = copy;
        guest_shift(-16);
        uint32_t to = CALL(SharedRef_GetObject, stream);
        guest_shift(16);
        CALL_THIS(VIRTUAL(to, 0x34), to, copy->vt, copy->held, copy->prev, copy->next);
        o[0x34] = 0;
        o[0x35] = 0;
        FIELD(uint32_t, o, 0x38) = 0;
        FIELD(uint32_t, o, 0x3c) = 0;
    }
    MUSIC = (uint32_t)(uintptr_t)o;
    if (!o || CALL_THIS(VIRTUAL(o, 4), o, (n << 8) + Music_Paths) || CALL_THIS(VIRTUAL(MUSIC, 0x24), MUSIC, entry[4])) goto failed;
    Music_Current = (Music *)(*what);
    Music_Group = FIELD(uint32_t, entry, 8);
    Music_FadeFrames = 0;
    CALL_THIS(VIRTUAL(MUSIC, 0x34), MUSIC, -10000);
    if (CALL_THIS(VIRTUAL(MUSIC, 0xc), MUSIC)) goto failed;
    int volume = (int)(FIELD(uint32_t, entry, 0xc) * Music_Volume) / 127;
    volume = (int)((uint32_t)volume * Music_AudibleVolume) / 127;
    uint32_t methods = FIELD(uint32_t, MUSIC, 0), db = CALL(Audio_VolumeToDecibels, &volume);
    if (!CALL_THIS(FIELD(uint32_t, methods, 0x34), MUSIC, db)) return 1;
failed:
    CALL(Audio_StopMusic);
    return 0;
}
