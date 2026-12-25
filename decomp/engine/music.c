/* Music streamed on its own thread */
#include "../types/audio.h"
#include "../types/audio_reader.h"
#include "../types/music.h"
#include "../types/music_player.h"
#include "../pictures.h"
#include "../types/win_app.h"

/* what it keeps on the original's stack */
typedef struct OpenFrame {
    uint8_t unused[0x14];
    SharedRef factory;          /* 0x14 */
    String path;                /* 0x24 */
} OpenFrame;

static inline uint32_t Text_Length(const char *text) {
    uint32_t length = 0;
    while (text[length] != 0) length++;
    return length;
}

static inline void Text_Copy(uint32_t to, const char *from, uint32_t length) {
    for (uint32_t i = 0; i < length; i++) ((char *)(uintptr_t)to)[i] = from[i];
}

static inline void Path_Release(uint8_t *text) {
    if (!text) return;
    uint8_t users = text[-1];
    if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
    else text[-1] = users - 1;
}

static inline void *Music_Interface(Music *self) {
    return (void *)(FIELD(uint32_t, self->vbtable, 4) + (uint32_t)self + 0x10);
}

/* Closes the old reader and has the factory open self->path. 0 is fine, 2 an empty path, 3 no reader */
GAME_FN(0x48ffe0, THISCALL, uint32_t, Music_OpenReader, (Music *self)) {
    OpenFrame *frame = (OpenFrame *)(uintptr_t)guest_frame();

    uint32_t blank_length = Text_Length((const char *)ADDR(String_Blank));
    uint32_t differs = CALL(String_CompareSub, &self->path, 0, self->path.length, ADDR(String_Blank), blank_length);
    if (differs == 0 || self->path.length == 0) return 2;
    VCALL(Music_Interface(self), MUSIC_CLOSE);

    /* a copy of the path, for the factory */
    const char *text = String_Text(&self->path);
    frame->path.alloc = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, &frame->path, 0);
    uint32_t length = Text_Length(text);
    if ((uint8_t)CALL(String_Reserve, &frame->path, length, 1) != 0) {
        Text_Copy((uint32_t)frame->path.text, text, length);
        frame->path.length = length;
        frame->path.text[length] = 0;
    }

    SharedRef *factory = (SharedRef *)VCALL(Music_Interface(self), MUSIC_GET_FACTORY, &frame->factory);
    self->reader = VCALL(factory->obj, 4, &frame->path);
    frame->factory.vtbl = ADDR(AudioFactoryRef_Vtable);
    SHARED_REF_LEAVE(&frame->factory, VCALL(obj, 0, 1))
    frame->factory.vtbl = ADDR(BaseRef_Vtable);
    Path_Release((uint8_t *)frame->path.text);
    uint32_t reader = self->reader;
    String_Reset(&frame->path);

    if (reader == 0) return 3;
    VCALL(reader, READER_SET_LOOPING, self->looping);
    self->total_size = VCALL(self->reader, READER_GET_SIZE);
    if (self->total_size == 0) self->total_size = 0xfffffffe;
    self->bytes_played = 0;
    self->opened = 1;
    return 0;
}

/* creates the stream buffer and the DirectSound buffer for this music, then applies its volume under the lock */
GAME_FN(0x4901e0, THISCALL, uint32_t, Music_CreateBuffers, (Music *self)) {
    self->stream = (StreamBuffer *)CALL(StreamBuffer_Create, self->device, self->reader);
    if (self->stream == NULL) {
        return 1;
    }
    self->dsound_buffer = VCALL(self->stream, STREAMBUFFER_CREATE_BUFFER, self->buffer_ms);
    if (self->dsound_buffer == 0) {
        return 2;
    }
    uint32_t buffer = self->dsound_buffer;
    CALL_STD(((uint32_t *)*(uint32_t *)buffer)[1], buffer);
    uint32_t volume = self->volume;
    CALL(Lockable_Enter, (Lockable *)ADDR(MusicLock));
    uint8_t *base = (uint8_t *)self + 0x10 + *(uint32_t *)(self->vbtable + 4);
    VCALL(base, MUSIC_SET_VOLUME, volume);
    CALL(Lockable_Leave, (Lockable *)ADDR(MusicLock));
    self->unknown_14 = 0;
    return 0;
}

#define VT_(o, off) (((uint32_t *)*(uint32_t **)(o))[(off) / 4])

/* refills the stream buffer with the bytes that played since the last check, under the music lock */
GAME_FN(0x490260, THISCALL, uint32_t, Music_CountPlayed, (Music *self)) {
    uint32_t cursors[3];
    CALL(Lockable_Enter, ADDR(MusicLock));
    uint32_t dsound = self->dsound_buffer;
    uint32_t vtbl = FIELD(uint32_t, dsound, 0);
    CALL_THIS(VT_(dsound, 0x10), vtbl, dsound, &cursors[0], &cursors[1]);
    uint32_t last = self->last_cursor;
    uint32_t play_cursor = cursors[0];
    uint32_t write_cursor = cursors[1];
    uint32_t fill = write_cursor;
    if (fill == last) {
        CALL(Lockable_Leave, ADDR(MusicLock));
        VCALL(self, 0x1c, 0x14);
        return 0;
    }
    if (fill > last) {
        fill -= last;
    } else {
        uint32_t size = VCALL(self->stream, STREAMBUFFER_GET_SIZE);
        fill = size + (write_cursor - self->last_cursor);
    }

    if (play_cursor < VCALL(self->stream, STREAMBUFFER_GET_OFFSET)) {
        StreamBuffer *stream = self->stream;
        cursors[2] = (uint32_t)stream;
        uint32_t buf_offset = VCALL(stream, STREAMBUFFER_GET_OFFSET);
        uint32_t buf_size = VCALL(stream, STREAMBUFFER_GET_SIZE);
        if (buf_offset + fill > buf_size + play_cursor) {
            uint32_t ahead = play_cursor - VCALL(self->stream, STREAMBUFFER_GET_OFFSET);
            uint32_t size = VCALL(self->stream, STREAMBUFFER_GET_SIZE);
            fill = size + ahead;
        }
    }
    if (play_cursor >= VCALL(self->stream, STREAMBUFFER_GET_OFFSET)) {
        if (VCALL(self->stream, STREAMBUFFER_GET_OFFSET) + fill > play_cursor) {
            fill = play_cursor - VCALL(self->stream, STREAMBUFFER_GET_OFFSET);
        }
    }

    uint32_t base = FIELD(uint32_t, self->vbtable, 0x4) + (uint32_t)self + 0x10;
    fill &= 0xfffffffc;
    uint32_t format = VCALL(base, MUSIC_GET_FORMAT);
    if (fill < (FIELD(uint32_t, format, 8) >> 1)) {
        CALL(Lockable_Leave, ADDR(MusicLock));
        VCALL(self, 0x1c, 0x14);
        return 0;
    }
    self->last_cursor = write_cursor;
    uint32_t filled = VCALL(self->stream, STREAMBUFFER_FILL, fill);
    self->bytes_played += filled;
    CALL(Lockable_Leave, ADDR(MusicLock));
    return filled == 0 && self->looping == 0;
}

enum { DSBUFFER_PLAY = 0x30, DSBUFFER_SET_CURRENT_POSITION = 0x34, DSBUFFER_STOP = 0x48 };

enum { THREAD_IS_RUNNING = 0x14, THREAD_SLEEP = 0x1c };

/* the second, virtual base of a Music: what the rest of the game calls through */
static inline void *ServiceBuffer_Music_Interface(Music *self) {
    return (void *)(*(uint32_t *)(self->vbtable + 4) + (uint32_t)self + 0x10);
}

static inline uint8_t Music_Running(Music *self) { return VCALL(self, THREAD_IS_RUNNING); }

static inline int32_t Music_TimeLeft(Music *self, uint32_t duration) {
    return duration - VCALL(ServiceBuffer_Music_Interface(self), MUSIC_GET_POSITION_MS);
}

/* The music thread's work: fills the buffer, starts it, keeps it filled and waits for the end */
GAME_FN(0x4903c0, THISCALL, void, Music_ServiceBuffer, (Music *self)) {
    if (self->opened == 0) {
        WIN32(SetEvent, self->event);
        return;
    }

    if (self->prepared == 0) {
        if (CALL(Music_CreateBuffers, self) != 0) {
            uint32_t event = self->event;
            self->opened = 0;
            WIN32(SetEvent, event);
            return;
        }

        uint32_t start = VCALL(self->reader, READER_MS_TO_BYTES, self->start_ms);
        if (self->dsound_buffer != 0 && self->stream != NULL) {
            COM_CALL(self->dsound_buffer, DSBUFFER_SET_CURRENT_POSITION, 0);
            self->last_cursor = 0;
            /* seven eighths of the buffer */
            uint32_t chunk = ((VCALL(self->stream, STREAMBUFFER_GET_SIZE) >> 3) * 7) & 0xfffffffc;
            VCALL(self->stream, STREAMBUFFER_REWIND, start);
            uint32_t filled = VCALL(self->stream, STREAMBUFFER_FILL, chunk);
            self->bytes_played += filled;
            if (chunk != filled) {
                uint32_t more = VCALL(self->stream, STREAMBUFFER_FILL, 0);
                self->bytes_played += more;
            }
        }
    }

    WIN32(SetEvent, self->event);
    COM_CALL(self->dsound_buffer, DSBUFFER_PLAY, 0, 0, 1);      /* 1: around and around */

    uint32_t duration = VCALL(ServiceBuffer_Music_Interface(self), MUSIC_GET_DURATION_MS);
    for (uint8_t running = Music_Running(self); running; running = Music_Running(self)) {
        uint32_t filled = CALL(Music_CountPlayed, self);
        int32_t left = Music_TimeLeft(self, duration);
        if (left < -200 || left > 200 || filled != 1) continue;

        for (;;) {
            left = Music_TimeLeft(self, duration);
            if (left < -100 || left > 100) {
                VCALL(self, THREAD_SLEEP, 20);
                continue;
            }
            break;
        }
        COM_CALL(self->dsound_buffer, DSBUFFER_STOP);
        while (Music_Running(self)) VCALL(self, THREAD_SLEEP, 20);
        self->prepared = 1;
        return;
    }

    COM_CALL(self->dsound_buffer, DSBUFFER_STOP);
    self->prepared = 1;
}

/* allocates the music player, sets up the shared DirectSound object on first use,
 * and returns the pointer to the Music interface */
GAME_FN(0x490550, CDECLCALL, uint32_t, Music_Create, (void)) {
    volatile uint32_t stack_pad = 0;
    Music *music = (Music *)CALL(Mem_Alloc, 0x70);
    if (music == NULL) {
        return 0;
    }

    music->vbtable = ADDR(Music_Vbtable);
    music->base_vtbl = ADDR(Music_BaseVtable);
    CALL(Thread_Init, music);

    SharedRef *factory = &music->factory;
    factory->obj = NULL;
    factory->vtbl = ADDR(AudioFactoryRef_Vtable);
    factory->prev = NULL;
    factory->next = NULL;

    music->path.alloc = 0;
    CALL(String_Tidy, &music->path, 0);

    /* read the vbtable before overwriting the thread vtable, and read it again afterwards */
    uint32_t *vbtable = (uint32_t *)music->vbtable;
    music->vtbl = ADDR(Music_ThreadVtable);
    uint32_t vbase_offset = vbtable[1];
    FIELD(uint32_t, vbase_offset + (uint32_t)music, 0x10) = ADDR(Music_Vtable);
    vbase_offset = ((uint32_t *)music->vbtable)[1];
    FIELD(uint32_t, vbase_offset + (uint32_t)music, 0xc) = vbase_offset - 0x5c;

    /* the first user owns the shared DirectSound object */
    if (DirectSound_Users++ == 0) {
        if (DirectSound_Owned == 0) {
            DirectSound_Owned = 0;
            DirectSound_Object = 0;
        } else {
            uint32_t old = CALL(OwnedPtr_Detach, ADDR(DirectSound_Owned));
            if (old != 0) {
                VCALL(old, 4, 1);
            }
        }
        uint32_t sound = CALL(Mem_Alloc, 0x18);
        if (sound != 0) {
            sound = CALL(DirectSound_Construct, sound);
        }
        DirectSound_Object = sound;
        DirectSound_Owned = 1;
    }
    (void)stack_pad;

    uint32_t device = DirectSound_Object;
    music->opened = 0;
    music->device = device;
    music->looping = 1;
    music->dsound_buffer = 0;
    music->stream = NULL;
    music->last_cursor = 0;
    music->buffer_ms = 4;
    music->reader = 0;
    music->bytes_played = 0;
    music->prepared = 0;
    music->total_size = 0xfffffffe;
    music->start_ms = 0;

    VCALL(factory, 4);

    uint32_t reader_factory = CALL(Mem_Alloc, 4);
    if (reader_factory != 0) {
        FIELD(uint32_t, reader_factory, 0) = ADDR(AudioReaderFactory_Vtable);
    }
    factory->obj = (void *)reader_factory;
    factory->prev = factory;
    factory->next = factory;

    music->event = 0;
    music->volume = 0;

    uint32_t return_offset = ((uint32_t *)music->vbtable)[1];
    return (uint32_t)music + return_offset + 0x10;
}

/* scalar deleting destructor: resets the vtable and frees the object when asked */
GAME_FN(0x490710, THISCALL, uint32_t *, AudioReaderFactory_Delete, (uint32_t *self, uint32_t flags)) {
    *self = ADDR(AudioReaderFactory_Vtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* sets the vtable of the thread base */
GAME_FN(0x490730, THISCALL, void, Music_ConstructBase, (uint32_t *self)) {
    *self = ADDR(Music_BaseVtable);
}

/* scalar deleting destructor of the thread base: resets the vtable, frees when asked */
GAME_FN(0x490740, THISCALL, uint32_t, Music_DeleteBase, (uint32_t *self, uint32_t flags)) {
    *self = ADDR(Music_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}

/* destructor: runs the real destructor, restores the base vtable, frees when asked */
GAME_FN(0x490760, THISCALL, uint32_t, Music_Delete, (Music *self, uint32_t flags)) {
    CALL(Music_Destruct, self);
    self->base_vtbl = ADDR(Music_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}

/* Music destructor: unprepares, releases its DirectSound buffer, reader and stream buffer, drops the
 * audio factory reference and the shared DirectSound object, then destroys the thread base */
GAME_FN(0x490790, THISCALL, uint32_t, Music_Destruct, (Music *self)) {
    uint8_t *base = (uint8_t *)self;
    SharedRef *factory = &self->factory;
    int32_t off;
    uint32_t obj;
    uint8_t owned;

    self->vtbl = ADDR(Music_ThreadVtable);
    off = FIELD(int32_t, self->vbtable, 4);
    FIELD(uint32_t, base + off, 0x10) = ADDR(Music_Vtable);
    off = FIELD(int32_t, self->vbtable, 4);
    FIELD(uint32_t, base + off, 0xc) = (uint32_t)(off - 0x5c);
    off = FIELD(int32_t, self->vbtable, 4);
    uint8_t *virtual_base = base + off + 0x10;
    VCALL(virtual_base, MUSIC_STOP, 0);

    obj = self->dsound_buffer;
    if (obj != 0) {
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 8), obj);
        self->dsound_buffer = 0;
    }

    obj = self->reader;
    if (obj != 0) {
        VCALL(obj, 4);
        self->reader = 0;
    }

    obj = (uint32_t)self->stream;
    if (obj != 0) {
        VCALL(obj, STREAMBUFFER_DELETE, 1);
        self->stream = NULL;
    }

    self->prepared = 0;
    self->opened = 0;

    if (--DirectSound_Users == 0) {
        owned = DirectSound_Owned;
        DirectSound_Owned = 0;
        if (owned == 0) {
            DirectSound_Object = 0;
        } else {
            uint32_t sound = DirectSound_Object;
            DirectSound_Object = 0;
            if (sound != 0) {
                VCALL(sound, 4, 1);
            }
        }
    }

    char *text = self->path.text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    String_Reset(&self->path);

    factory->vtbl = ADDR(AudioFactoryRef_Vtable);
    SHARED_REF_LEAVE(factory,
        VCALL(obj, 0, 1);
    )
    factory->vtbl = ADDR(BaseRef_Vtable);
    return CALL(Thread_Destroy, (uint32_t *)self);
}

/* static initializer: constructs the MusicLock, then registers its exit handler */
GAME_FN(0x490900, CDECLCALL, uint32_t, MusicLock_StaticInit, (void)) {
    CALL(MusicLock_Construct);
    return CALL(MusicLock_RegisterExit);
}

/* constructs the MusicLock singleton (a Lockable at a fixed address) */
GAME_FN(0x490910, CDECLCALL, uint32_t, MusicLock_Construct, (void)) {
    return CALL(Lockable_Construct, (void *)ADDR(MusicLock));
}

/* registers MusicLock_Destruct with the exit list */
GAME_FN(0x490920, CDECLCALL, uint32_t, MusicLock_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_MusicLock_Destruct);
}

/* one-shot: destroys the MusicLock singleton only the first time this runs */
GAME_FN(0x490930, CDECLCALL, void, MusicLock_Destruct, (void)) {
    if (!(MusicLock_Destroyed & 1)) {
        MusicLock_Destroyed |= 1;
        CALL(Lockable_Destruct, (void *)ADDR(MusicLock));
    }
}

static inline uint32_t OpenFile_Text_Length(const char *text) {
    volatile const char *scan = text;
    uint32_t length = 0;
    while (scan[length] != 0) length++;
    return length;
}

/* whole words first, then the bytes left over */
static inline void OpenFile_Text_Copy(uint32_t to, const char *from, uint32_t length) {
    uint32_t words = length >> 2;
    uint32_t rest = length & 3;
    volatile uint32_t *to_word = (volatile uint32_t *)(uintptr_t)to;
    volatile const uint32_t *from_word = (volatile const uint32_t *)from;
    while (words != 0) {
        *to_word = *from_word;
        to_word++;
        from_word++;
        words--;
    }
    volatile char *to_byte = (volatile char *)to_word;
    volatile const char *from_byte = (volatile const char *)from_word;
    while (rest != 0) {
        *to_byte = *from_byte;
        to_byte++;
        from_byte++;
        rest--;
    }
}

/* std::string::assign, written out */
static inline void String_Put(String *string, const char *from, uint32_t length) {
    if (length > 0xfffffffd) CALL(String_ThrowLengthError);
    uint8_t *text = (uint8_t *)string->text;
    if (text) {
        uint8_t users = text[-1];
        if (users != 0 && users != 0xff) {
            if (length == 0) {
                text[-1] = users - 1;
                String_Reset(string);
                return;
            }
            goto grow;
        }
    }
    if (length == 0) {
        CALL(String_Tidy, string, 1);
        return;
    }
    if (string->room > 0x1f || string->room < length) {
        CALL(String_Tidy, string, 1);
grow:
        CALL(String_Grow, string, length);
    }
    OpenFile_Text_Copy((uint32_t)string->text, from, length);
    string->length = length;
    string->text[length] = 0;
}

/* Stops what's playing and opens another file. self is the Music's second base */
GAME_FN(0x490a20, THISCALL, uint32_t, Music_OpenFile, (uint8_t *self, const char *path, uint32_t looping)) {
    /* the number in front of self says how far the base has moved */
    Music *music = (Music *)(self - FIELD(uint32_t, self, -4) - 0x6c);
    VCALL(FIELD(uint32_t, music->vbtable, 4) + (uint32_t)music + 0x10, MUSIC_CLOSE);
    music->looping = looping;

    String_Put(&music->path, path, OpenFile_Text_Length(path));

    uint32_t error = CALL(Music_OpenReader, music);
    if (error != 0) {
        music->opened = 0;
        return error & 0xffffff00;
    }
    return 1;
}

/* adjustor thunk: subtracts the offset stored just before the object from 'this', then tail-jumps to Music_Play */
GAME_FN(0x490b10, THISCALL, uint32_t, Music_PlayThunk, (uint8_t *self)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    return CALL(Music_Play, self - delta);
}

/* waits for the worker: clears the prepared flag, creates an event, starts the reader thread, waits on the event, then closes it */
GAME_FN(0x490b20, THISCALL, uint32_t, Music_Play, (uint8_t *self)) {
    Music *music = (Music *)(self - 0x6c);
    if (music->opened == 0) {
        return 0;
    }
    CALL(Music_OpenReader, music);
    music->prepared = 0;
    music->event = WIN32(CreateEventA, 0, 0, 0, 0);
    VCALL(music, 0x04);
    WIN32(WaitForSingleObject, music->event, 0xffffffff);
    WIN32(CloseHandle, music->event);
    music->event = 0;
    return 1;
}

/* Stops an opened music player through its control interface and waits until the player thread is done. */
GAME_FN(0x490b80, THISCALL, uint8_t, Music_Stop, (void *thisPtr, uint32_t unusedArg)) {
    /* the dword in front of the interface at Music + 0x6c steps back to the object's base */
    uint32_t base = (uint32_t)thisPtr - *(uint32_t *)((uint8_t *)thisPtr - 4);

    if (*(uint8_t *)(base - 0x56) == 0) {
        return 0;
    }

    uint32_t music = base - 0x6c;
    uint32_t vtable = *(uint32_t *)music;

    if ((uint8_t)CALL_THIS(*(uint32_t *)(vtable + 0x14), music) != 0) {
        vtable = *(uint32_t *)music;
        CALL_THIS(*(uint32_t *)(vtable + 8), music);

        vtable = *(uint32_t *)music;
        uint32_t finished = CALL_THIS(*(uint32_t *)(vtable + 0x1c), music, 100);

        while (finished == 0) {
            vtable = *(uint32_t *)music;
            finished = CALL_THIS(*(uint32_t *)(vtable + 0x1c), music, 100);
        }
    }

    return 1;
}

/* adjusts an embedded-object pointer back to its owning object, then tail-calls the method at Music_IsPlaying */
GAME_FN(0x490be0, THISCALL, uint32_t, Music_IsPlayingThunk, (uint8_t *self)) {
    uint8_t *owner = self - *(uint32_t *)(self - 4);
    return CALL(Music_IsPlaying, owner);
}

/* A song counts as playing while its position is still being reported and it has a buffer to fill. */
GAME_FN(0x490bf0, THISCALL, uint32_t, Music_IsPlaying, (uint8_t *self)) {
    /* this is the player interface at Music + 0x6c; the vbtable at Music + 0x10 says where it sits */
    Music *music = (Music *)(self - 0x6c);
    uint32_t delta = FIELD(uint32_t, (void *)music->vbtable, 4);
    void *iface = (uint8_t *)&music->vbtable + delta;
    uint32_t position = VCALL(iface, MUSIC_GET_POSITION_MS);

    if ((int32_t)position >= 0 && !music->prepared && music->dsound_buffer != 0) {
        return 1;
    }
    return 0;
}

/* adjusts this, then asks the sound object for its frequency into a stack slot; -1 without one, -2 if the call fails */
GAME_FN(0x490c30, THISCALL, uint32_t, Music_GetFrequency, (uint8_t *self)) {
    uint8_t *base = self - *(uint32_t *)(self - 4);
    Music *music = (Music *)(base - 0x6c);
    uint32_t frequency = (uint32_t)base;
    void *sound = (void *)music->dsound_buffer;
    if (sound == NULL) {
        return 0xffffffff;
    }
    if (CALL_STD(*(uint32_t *)(*(uint32_t *)sound + 0x20), sound, &frequency) != 0) {
        return 0xfffffffe;
    }
    return frequency;
}

/* sets the sound object's frequency, accepting 0 or the range 100..100000 */
GAME_FN(0x490c70, THISCALL, uint32_t, Music_SetFrequency, (uint8_t *self, uint32_t value)) {
    uint8_t *base = self - *(uint32_t *)(self - 4);
    Music *music = (Music *)(base - 0x6c);
    void *sound = (void *)music->dsound_buffer;
    if (sound == NULL) {
        return 1;
    }
    if ((value > 99 && value < 0x186a1) || value == 0) {
        if (CALL_STD(*(uint32_t *)(*(uint32_t *)sound + 0x44), sound, value) == 0) {
            return 0;
        }
    }
    return 2;
}

/* forwards to virtual slot 0x10 of the reader, or 0 if there is none */
GAME_FN(0x490cc0, THISCALL, uint32_t, Music_GetDurationMs, (uint8_t *self)) {
    uint8_t *base = self - *(uint32_t *)(self - 4);
    Music *music = (Music *)(base - 0x6c);
    if (music->reader == 0) {
        return 0;
    }
    return VCALL((void *)music->reader, 0x10);
}

/* Music_GetVolume: asks the sound buffer when there is one, else returns the stored volume */
GAME_FN(0x490ce0, THISCALL, uint32_t, Music_GetVolume, (uint8_t *self))
{
    uint8_t *music = (uint8_t *)self - *(uint32_t *)((uint8_t *)self - 4);
    uint32_t buffer = FIELD(uint32_t, music, -0x18);
    if (buffer == 0)
        return FIELD(uint32_t, music, -0x28);   /* Music.volume */

    uint32_t found = (uint32_t)music;
    uint32_t failed = CALL_STD(*(uint32_t *)(*(uint32_t *)buffer + 0x18), buffer, &found);
    return failed ? 0 : found;
}

/* Music_SetVolume: stores the volume, then forwards it to the sound buffer if there is one */
GAME_FN(0x490d20, THISCALL, uint32_t, Music_SetVolume, (uint8_t *self, uint32_t value)) {
    uint8_t *music = (uint8_t *)self - *(uint32_t *)((uint8_t *)self - 4);
    FIELD(uint32_t, music, -0x28) = value;   /* Music.volume */

    uint32_t buffer = FIELD(uint32_t, music, -0x18);
    if (buffer == 0)
        return 1;

    return CALL_STD(*(uint32_t *)(*(uint32_t *)buffer + 0x3c), buffer, value);
}

/* adjustor thunk: drops the offset stored before the object and tail-calls Music_GetPositionMs */
GAME_FN(0x490d50, THISCALL, uint32_t, Music_GetPositionMsThunk, (uint32_t self)) {
    uint32_t owner = self - *(uint32_t *)(uintptr_t)(self - 4);
    guest_shift(4);   /* a jmp */
    return CALL(Music_GetPositionMs, owner);
}

enum { DSBUFFER_GET_CURRENT_POSITION = 0x10 };

/* what it keeps on the original's stack */
typedef struct CursorFrame {
    uint8_t unused[0xc];
    uint32_t filled_to;         /* 0x0c  first the write cursor, then where the stream fills next */
    uint32_t play;              /* 0x10 */
} CursorFrame;

/* How far into the track what's heard is, in milliseconds. self is the Music's second base */
GAME_FN(0x490d60, THISCALL, int32_t, Music_GetPositionMs, (uint8_t *self)) {
    Music *music = (Music *)(self - 0x6c);
    CursorFrame *cursors = (CursorFrame *)(uintptr_t)guest_frame();

    if (music->dsound_buffer != 0) {
        COM_CALL(music->dsound_buffer, DSBUFFER_GET_CURRENT_POSITION, &cursors->play, &cursors->filled_to);
        uint32_t filled_to = VCALL(music->stream, STREAMBUFFER_GET_OFFSET);
        uint32_t play = cursors->play;
        uint32_t bytes_played = music->bytes_played;
        cursors->filled_to = filled_to;

        /* what is in the buffer and hasn't been heard yet */
        uint32_t waiting;
        if (filled_to < play) {
            waiting = VCALL(music->stream, STREAMBUFFER_GET_SIZE) + (filled_to - play);
        } else if (filled_to > play) {
            waiting = filled_to - play;
        } else {
            if (music->prepared == 0) return music->start_ms;
            waiting = VCALL(music->stream, STREAMBUFFER_GET_SIZE);
        }

        uint32_t start = VCALL(music->reader, READER_MS_TO_BYTES, music->start_ms);
        uint32_t position = (start + (bytes_played - waiting)) % music->total_size;
        void *interface = (void *)(FIELD(uint32_t, music->vbtable, 4) + (uint32_t)music + 0x10);
        WaveFormat *format = (WaveFormat *)VCALL(interface, MUSIC_GET_FORMAT);
        if (format && format->bytes_per_second != 0) {
            return WIN32(MulDiv, position, 1000, format->bytes_per_second);
        }
    }
    return music->start_ms;
}

/* adjustor thunk: forwards to the reader's vtable slot 0x20, or returns 0 when there is no reader */
GAME_FN(0x490e20, THISCALL, uint32_t, Music_GetFormat, (void *self)) {
    uint8_t *music = (uint8_t *)self - *(uint32_t *)((uint8_t *)self - 4);
    uint32_t reader = FIELD(uint32_t, music, -0x3c);
    if (reader == 0)
        return 0;
    return CALL_THIS(*(uint32_t *)(*(uint32_t *)reader + 0x20), reader);
}

/* adjustor thunk: applies the offset stored before the object plus a fixed -0x6c bias, then forwards the flags */
GAME_FN(0x490e40, THISCALL, uint32_t, Music_DeleteThunk, (uint8_t *self, uint32_t flags)) {
    uint8_t *music = self - *(uint32_t *)(self - 4) - 0x6c;
    return CALL(Music_Delete, music, flags);
}

/* adjustor thunk: forwards to Music_Close with this adjusted by the dword stored just before the object */
GAME_FN(0x490e50, THISCALL, uint32_t, Music_CloseThunk, (uint8_t *self)) {
    uint8_t *music = self - *(uint32_t *)(self - 4);
    return CALL(Music_Close, music);
}

/* Releases the DirectSound buffer, the audio reader and the stream buffer, then clears the flags. */
GAME_FN(0x490e60, THISCALL, uint32_t, Music_Close, (uint8_t *self)) {
    /* this is the virtual base at 0x6c; the complete object starts 0x6c earlier */
    Music *music = (Music *)(self - 0x6c);

    uint32_t base_offset = FIELD(uint32_t, music->vbtable, 4);
    void *base = (void *)(base_offset + (uint32_t)self - 0x5c);
    VCALL(base, MUSIC_STOP, 0);

    uint32_t dsound_buffer = music->dsound_buffer;
    if (dsound_buffer != 0) {
        uint32_t buffer_vtbl = FIELD(uint32_t, dsound_buffer, 0);
        /* the original passes the vtable pointer as the first argument here */
        CALL_THIS(FIELD(uint32_t, buffer_vtbl, 8), buffer_vtbl, dsound_buffer);
        music->dsound_buffer = 0;
    }
    uint32_t reader = music->reader;
    if (reader != 0) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, reader, 0), 0x04), reader);
        music->reader = 0;
    }
    StreamBuffer *stream = music->stream;
    if (stream != 0) {
        VCALL(stream, STREAMBUFFER_DELETE, 1);
        music->stream = 0;
    }
    music->prepared = 0;
    music->opened = 0;
    return 0;
}

/* moves the by-value reference in the arguments {vtable, object, next, prev} into the member, then destroys it */
GAME_FN(0x490ec0, THISCALL, void, Music_SetFactory,
        (void *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4))
{
    SharedRef *ref = STACK_ARGS(SharedRef, 0);
    /* the vtordisp displacement for the secondary base sits at this-4 */
    Music *object = (Music *)((uint8_t *)self - FIELD(uint32_t, self, -4) - 0x6c);
    SharedRef *node = &object->factory;
    SharedRef *next, *obj;

    if (node != ref) {
        VCALL(node, 4);

        next = ref->next;
        if (next != 0) {
            node->next = ref;
            SharedRef *prev = ref->prev;
            node->prev = prev;
            prev->next = node;
            next = ref->next;
            ref->prev = node;
        }
        obj = ref->obj;
        node->obj = obj;
    } else {
        obj = ref->obj;
        next = ref->next;
    }

    ref->vtbl = ADDR(AudioFactoryRef_Vtable);
    if (next == 0)
        return;
    if (next == ref) {
        if (obj != 0)
            VCALL(obj, 0, 1);
        return;
    }
    next->prev = ref->prev;
    ref->prev->next = ref->next;
}

/* returns a new reference to the factory, linked into the factory's ring of references */
GAME_FN(0x490f90, THISCALL, uint32_t, Music_GetFactory, (uint8_t *self, SharedRef *node)) {
    /* the vtordisp displacement for the secondary base sits at this-4 */
    Music *object = (Music *)(self - FIELD(uint32_t, self, -4) - 0x6c);
    SharedRef *factory = &object->factory;

    SharedRef *first = factory->next;
    node->vtbl = ADDR(AudioFactoryRef_Vtable);
    if (first != 0) {
        node->next = factory;
        node->prev = factory->prev;
        factory->prev->next = node;
        factory->prev = node;
        node->obj = factory->obj;
    } else {
        node->next = NULL;
        node->prev = NULL;
        node->obj = factory->obj;
    }
    return (uint32_t)node;
}

/* the vtordisp displacement for the secondary base sits at this-4 */
GAME_FN(0x490ff0, THISCALL, uint32_t, Music_SetStartMs, (uint8_t *self, uint32_t value)) {
    Music *object = (Music *)(self - FIELD(uint32_t, self, -4) - 0x6c);
    object->start_ms = value;
    return value;
}

GAME_FN(0x491010, THISCALL, uint32_t, Music_GetStartMs, (uint8_t *self)) {
    /* the vtordisp displacement for the secondary base sits at this-4 */
    Music *object = (Music *)(self - FIELD(uint32_t, self, -4) - 0x6c);
    return object->start_ms;
}

/* adjustor thunk: rebase this by the displacement at this-4, then tail-call the real method */
GAME_FN(0x491030, THISCALL, uint32_t, Music_SetLoopingThunk, (uint8_t *self, uint32_t value)) {
    uint8_t *adjusted = self - FIELD(uint32_t, self, -4);
    return CALL(Music_SetLooping, adjusted, value);
}

/* sets the looping flag under a lock and forwards it to the audio reader */
GAME_FN(0x491040, THISCALL, uint32_t, Music_SetLooping, (uint8_t *self, uint32_t value)) {
    Music *object = (Music *)(self - 0x6c);
    CALL(Lockable_Enter, ADDR(MusicLock));
    object->looping = (uint8_t)value;
    uint32_t reader = object->reader;
    if (reader != 0)
        VCALL(reader, 0x1c, value);
    return CALL(Lockable_Leave, ADDR(MusicLock));
}

/* returns a byte from the object behind this, found through the signed displacement stored at this-4 */
GAME_FN(0x491070, THISCALL, uint8_t, Music_IsLooping, (uint8_t *self, uint32_t ignored)) {
    (void)ignored;
    uint8_t *base = self - *(int32_t *)(self - 4);
    return *(uint8_t *)(base - 0x57);
}

/* Initialises the sound-file table: builds full paths from a base dir and the name list at Music_Table */
GAME_FN(0x5c1180, CDECLCALL, uint8_t, Music_Init, (uint32_t baseDir)) {
    if (Music_IsReady != 0) {
        return 0;
    }
    CALL(Mem_Fill32, &Music_Count, 0, 9);
    Music_Tag = MUSIC_TAG;
    CALL(Audio_DeleteMusic);
    if (baseDir == 0) {
        CALL(Music_Shutdown);
        return 0;
    }
    Music_Folder = baseDir;
    Music_Count = 0;
    if (GAME_VAR(uint32_t, ADDR(Music_Table)) == 0) {
        CALL(Music_Shutdown);
        return 0;
    }
    {
        int32_t count = 0;
        uint32_t entry = ADDR(Music_Table);
        uint32_t next;
        do {
            next = *(uint32_t *)(entry + 0x10);
            entry += 0x10;
            count++;
        } while (next != 0);
        Music_Count = count;
        if (count == 0) {
            CALL(Music_Shutdown);
            return 0;
        }
        Music_Paths = CALL(Mem_Alloc, (uint32_t)count << 8);
        if (Music_Paths == 0) {
            CALL(Music_Shutdown);
            return 0;
        }
    }
    {
        int32_t index = 0;
        uint32_t pathOffset = 0;
        uint32_t name = ADDR(Music_Table);
        while (index < Music_Count) {
            WIN32_CDECL(wsprintfA, Music_Paths + pathOffset,
                       STR(0x5f0a0c, "%s%s"), Music_Folder, *(uint32_t *)name);
            index++;
            name += 0x10;
            pathOffset += 0x100;
        }
    }
    Music_Volume = 127;
    Music_AudibleVolume = 127;
    Music_IsReady = 1;
    return 1;
}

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

/* goes on with fading the music, stops it at the end and starts what's waiting */
GAME_FN(0x5c12b0, CDECLCALL, uint8_t, Music_UpdateFade, (void))
{
    void *music = (void *)Music_Stream;
    if (music && !(uint8_t)VCALL(music, 0x1c) && !Music_FadeFrames) {
        CALL(Audio_StopMusic);
    } else if (Music_Queued && !Music_FadeFrames) {
        CALL(Music_Start, &Music_Queued);
        Music_Queued = 0;
    }
    if (!Music_FadeFrames) {
        return 1;
    }
    music = (void *)Music_Stream;
    if (music) {
        int32_t volume = (int32_t)(VCALL(music, 0x38) + Music_FadeStep);
        if (volume < -10000) {
            volume = -10000;
        } else if (volume > 0) {
            volume = 0;
        }
        music = (void *)Music_Stream;
        VCALL(music, 0x34, volume);
    }
    if (!--Music_FadeFrames) {
        CALL(Audio_StopMusic);
    }
    return 1;
}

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

/* Scales the new audible volume by the track's table entry and Music_Volume, then sets it on the stream */
GAME_FN(0x5c13f0, CDECLCALL, uint32_t, Music_SetAudibleVolume, (uint32_t *volume_ptr)) {
    uint32_t stream = Music_Stream;
    uint32_t audible = *volume_ptr;
    Music_AudibleVolume = audible;

    if (stream != 0) {
        uint32_t offset = ((uint32_t)Music_Current & 0x0fffffff) << 4;
        uint32_t table_volume = *(const uint32_t *)((const uint8_t *)&Music_TableVolumes + offset);
        uint32_t product1 = table_volume * Music_Volume;
        int32_t scaled = (int32_t)product1 / 127;
        uint32_t product2 = (uint32_t)scaled * audible;
        int32_t level = (int32_t)product2 / 127;

        int32_t value = level;
        uint32_t vtable = *(volatile uint32_t *)stream;
        uint32_t decibels = CALL(Audio_VolumeToDecibels, &value);
        uint32_t this_addr = Music_Stream;
        uint32_t callback = *(volatile uint32_t *)(vtable + 0x34);
        uint32_t result = CALL_THIS(callback, (void *)this_addr, decibels);

        if (result != 0) {
            return 0;
        }
    }
    return 1;
}

/* Queues a track; it starts once the old one has faded out. */
GAME_FN(0x5c1480, CDECLCALL, uint32_t, Music_Request, (uint32_t *handle, uint32_t target)) {
    uint32_t track = *handle;

    if ((track & 0xf0000000u) != 0x20000000u) {
        return 0;
    }
    if ((track & 0x0fffffffu) >= CALL(Music_GetTrackCount)) {
        return 0;
    }

    if ((uint32_t)Music_Current == *handle && Music_Stream != 0) {
        StreamBuffer *stream = (StreamBuffer *)Music_Stream;
        if ((uint8_t)VCALL(stream, STREAMBUFFER_SILENCE) != 0) {
            return ADDR(Music_Tag);
        }
    }

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 8);
    *slot = ADDR(Music_Tag);
    if ((uint8_t)CALL(Music_FadeOutSlot, slot, target) == 0) {
        return 0;
    }

    Music_Queued = *handle;
    return ADDR(Music_Tag);
}

/* returns nonzero if *handle is set and both sub-checks succeed; return value keeps the original upper EAX bits */
GAME_FN(0x5c1500, CDECLCALL, uint32_t, Music_FadeOutSlot, (uint32_t *handle, uint32_t target)) {
    if (*handle == 0) {
        return (uint32_t)handle & 0xffffff00u;
    }

    uint32_t r = CALL(Music_IsSlotValid, handle);
    if ((r & 0xff) == 0) {
        return r;
    }

    r = CALL(Music_StartFade, target);
    return (r & 0xffffff00u) | ((r & 0xff) != 0);
}

/* Checks the global stream object and, in group 1, a second condition; returns false only if Music_StartFade fails. */
GAME_FN(0x5c1530, CDECLCALL, uint32_t, Music_FadeOutEffectGroup, (uint32_t target)) {
    StreamBuffer *stream = (StreamBuffer *)Music_Stream;
    if (stream == 0) {
        return 1;
    }

    uint32_t state = VCALL(stream, STREAMBUFFER_SILENCE);
    if ((uint8_t)state != 0 && Music_Group == 1) {
        uint32_t r = CALL(Music_StartFade, target);
        if ((uint8_t)r == 0) {
            return r;
        }
        return (r & 0xffffff00u) | 1u;
    }
    return (state & 0xffffff00u) | 1u;
}

/* returns 0 only when the global stream object is active, group is 2, and the check at Music_StartFade fails */
GAME_FN(0x5c1570, CDECLCALL, uint32_t, Music_FadeOutMusicGroup, (uint32_t target)) {
    StreamBuffer *stream = (StreamBuffer *)Music_Stream;
    if (stream != 0) {
        uint32_t state = VCALL(stream, STREAMBUFFER_SILENCE);
        if ((state & 0xff) != 0 && Music_Group == 2) {
            state = CALL(Music_StartFade, target);
            if ((state & 0xff) == 0) {
                return state;
            }
        }
    }
    return 1;
}

/* returns the global at Music_Count */
GAME_FN(0x5c15b0, CDECLCALL, uint32_t, Music_GetTrackCount, (void)) {
    return Music_Count;
}

/* returns nonzero if the pointer stored at *handle is non-null and its first dword equals the magic tag 0x57331002 */
GAME_FN(0x5c15c0, CDECLCALL, uint32_t, Music_IsSlotValid, (uint32_t *handle)) {
    uint32_t obj = *handle;
    if (obj == 0) {
        return 0;
    }
    return (obj & 0xffffff00u) | (*(uint32_t *)obj == 0x57331002u ? 1u : 0u);
}

/* returns nonzero if the object referenced by *handle is in a usable/active state */
GAME_FN(0x5c15e0, CDECLCALL, uint32_t, Music_IsStopped, (uint32_t *handle)) {
    uint32_t r = CALL(Music_GetIndex, handle);
    if ((int32_t)r < 0) {
        return r & 0xffffff00u;
    }

    uint32_t track = *handle;
    if (Music_Queued == track) {
        return track & 0xffffff00u;
    }

    if ((uint32_t)Music_Current == track) {
        StreamBuffer *stream = (StreamBuffer *)Music_Stream;
        if (stream != 0) {
            uint32_t state = VCALL(stream, STREAMBUFFER_SILENCE);
            if ((state & 0xff) != 0) {
                return state & 0xffffff00u;
            }
            return (state & 0xffffff00u) | 1u;
        }
    }
    return (track & 0xffffff00u) | 1u;
}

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

/* starts fading the music out over *frames frames, unless such a fade is already running; always returns 1 */
GAME_FN(0x5c1960, CDECLCALL, uint8_t, Music_StartFade, (int32_t *frames)) {
    int32_t count = *frames;
    uint32_t *player = (uint32_t *)Music_Stream;
    int32_t volume;

    if (player == NULL) return 1;
    if ((uint8_t)VCALL(player, MUSICPLAYER_IS_PLAYING) == 0) return 1;
    {
        uint32_t fade = Music_FadeFrames;
        if (fade != 0 && fade < (uint32_t)(count + 1)) return 1;
    }
    if (count < 5) count = 5;
    player = (uint32_t *)Music_Stream;
    if (player == NULL) {
        volume = 0;
    } else {
        volume = (int32_t)VCALL(player, MUSICPLAYER_GET_VOLUME);
        if (volume <= -5000) {
            CALL(Audio_StopMusic);
            return 1;
        }
    }
    Music_FadeFrames = count + 1;
    Music_FadeStep = (-5000 - volume) / count;
    return 1;
}

/* stops the global music player and deletes it; returns true */
GAME_FN(0x5c19e0, CDECLCALL, uint8_t, Audio_StopMusic, (void)) {
    if (Music_Stream != 0) CALL_THIS(VIRTUAL(Music_Stream, MUSICPLAYER_STOP), Music_Stream);
    CALL(Audio_DeleteMusic);
    return 1;
}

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

/* extracts a tagged 28-bit index and validates it against the current track count */
GAME_FN(0x5c1a30, CDECLCALL, uint32_t, Music_GetIndex, (const uint32_t *p)) {
    uint32_t value = *p;
    if ((value & 0xf0000000) != 0x20000000) {
        return 0xffffffff;
    }
    uint32_t index = value & 0x0fffffff;
    if ((int32_t)index >= (int32_t)CALL(Music_GetTrackCount)) {
        return 0xffffffff;
    }
    return index;
}

GAME_EMPTY_INIT(0x5c1a70, Music_StaticInit1)
GAME_EMPTY_INIT(0x5c1aa0, Music_StaticInit2)
