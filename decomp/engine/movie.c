/* DirectShow movie playback */
#include "../film.h"
#include "../types/movie.h"
#include "../pictures.h"

/* Creates the DirectShow multimedia stream object. */
GAME_FN(0x54bbd0, THISCALL, uint32_t, MovieStream_Construct, (MovieStream *self)) {
    self->vtbl = ADDR(MovieStream_Vtable);
    CALL(Com_InitThread);
    if ((int32_t)WIN32(CoCreateInstance, ADDR(Movie_ClsidAMultiMediaStream), 0, 1, ADDR(Movie_IidIMediaStream), &self->com) < 0) {
        Movie_HasDirectShow = 0;
        self->com = 0;
        return (uint32_t)self;
    }
    Movie_HasDirectShow = 1;
    return (uint32_t)self;
}

GAME_DELETE(0x54bc20, MovieStream_Delete, MovieStream_Destruct)

/* releases the owned COM object and notifies the thread manager */
GAME_FN(0x54bc40, THISCALL, uint32_t, MovieStream_Destruct, (MovieStream *self)) {
    uint32_t com = self->com;
    self->vtbl = ADDR(MovieStream_Vtable);
    if (com != 0) {
        uint32_t interface = *(volatile uint32_t *)(uintptr_t)com;
        CALL_THIS(*(uint32_t *)(uintptr_t)(interface + 8), (void *)(uintptr_t)interface, com);
        self->com = 0;
    }
    return CALL(Com_ReleaseThread);
}

/* builds a Movie: hooks, surfaces, canvas and file, plus a DirectShow front end when it is available */
GAME_FN(0x54bc70, THISCALL, void *, Movie_Construct, (Movie *self)) {
    self->vtbl = (ADDR(Movie_Vtable) + 0x68);
    CALL(UnderHook_Construct, &self->hook);
    CALL(Surface_Construct, &self->frame);
    CALL(Surface_Construct, &self->frame_32bit);
    CALL(CanvasRef_Construct, (uint8_t *)self + 0x114);
    CALL(GameFile_Construct, (uint8_t *)self + 0x130);

    self->path[0] = ORIG_STACK(uint8_t, 0x0f);
    CALL(WideString_Tidy, self->path, 0);

    self->owns_stream = 0;
    self->holder = NULL;
    self->vtbl = ADDR(Movie_Vtable);
    self->hook.vtbl = ADDR(Movie_HookVtable);
    self->mm_stream = 0;
    self->stream = 0;
    self->video = 0;
    self->ddraw_video = 0;
    self->sample = 0;
    self->audio = 0;

    uint8_t owns = self->owns_stream;
    self->owns_stream = 0;
    if (owns == 0) {
        self->holder = NULL;
    } else {
        MovieStream *old_holder = self->holder;
        self->holder = NULL;
        if (old_holder != NULL) {
            uint32_t vtbl = *(uint32_t *)(uintptr_t)old_holder;
            CALL_THIS(*(uint32_t *)(uintptr_t)vtbl, (void *)(uintptr_t)old_holder, 1);
        }
    }

    uint32_t alloc = CALL(Mem_Alloc, 8);
    uint32_t stream = 0;
    if (alloc != 0) {
        stream = CALL(MovieStream_Construct, (MovieStream *)alloc);
    }
    self->holder = (MovieStream *)stream;
    self->owns_stream = 1;

    FIELD(uint8_t, self, 0x179) = Movie_HasDirectShow;

    uint32_t com = self->holder->com;

    self->unknown_1a0[0] = 0;
    self->saved_time[0] = 0;
    self->mm_stream = com;
    self->opened = 0;
    self->mode_byte = 0;
    self->active = 0;
    self->unknown_174 = 0;
    self->volume = 0;
    self->play_count = 0;
    self->y = 0;
    self->x = 0;
    self->frame_height = 0;
    self->frame_width = 0;
    self->height = 0;
    self->width = 0;
    self->unknown_12e[0] = 0;
    self->stretch = 0;
    self->center = 0;
    self->unknown_1a0[1] = 0;
    self->saved_time[1] = 0;

    return self;
}

/* the same as its method 0x14 */
GAME_FN(0x54be40, THISCALL, uint32_t, Movie_Resume, (Movie *self)) {
    guest_shift(4);   /* a jmp */
    return VCALL(self, MOVIE_PLAY);
}

GAME_FN(0x54be50, THISCALL, uint8_t, Movie_GetModeByte, (Movie *self)) {
    return self->mode_byte;
}

/* returns the address of the movie's field at 0x120 */
GAME_FN(0x54be60, THISCALL, uint32_t, Movie_GetDrawPos, (Movie *self)) {
    return (uint32_t)&self->active;
}

/* returns the address of the movie's field at 0x12e */
GAME_FN(0x54be70, THISCALL, uint32_t, Movie_GetField12E, (Movie *self)) {
    return (uint32_t)self->unknown_12e;
}

/* returns the address of the movie's field at 0x18d */
GAME_FN(0x54be80, THISCALL, uint32_t, Movie_GetCenterFlag, (Movie *self)) {
    return (uint32_t)&self->center;
}

GAME_FN(0x54be90, THISCALL, uint8_t, Movie_IsOpen, (Movie *self)) {
    return self->ready;
}

GAME_FN(0x54bea0, THISCALL, uint8_t, Movie_HasAudio, (Movie *self)) {
    return self->has_audio;
}

/* only positive sizes change the stored width and height */
GAME_FN(0x54beb0, THISCALL, void, Movie_SetSize, (Movie *self, int32_t width, int32_t height, uint32_t stretch)) {
    if (width > 0) {
        self->width = width;
    }
    if (height > 0) {
        self->height = height;
    }
    self->stretch = (uint8_t)stretch;
}

GAME_DELETE(0x54bef0, Movie_Delete, Movie_Destruct)

/* tears down the object's members and resets its vtable */
GAME_FN(0x54bf10, THISCALL, uint32_t, Movie_Destruct, (Movie *self)) {
    uint32_t result;

    self->vtbl = ADDR(Movie_Vtable);
    self->hook.vtbl = ADDR(Movie_HookVtable);
    CALL(Movie_Close, self);

    if (self->owns_stream != 0 && self->holder != NULL) {
        VCALL(self->holder, MOVIE_DELETE, 1);
    }

    char *text = FIELD(String, self, 0x160).text;
    if (text != NULL) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 2);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
    String_Reset(&FIELD(String, self, 0x160));

    CALL(GameFile_Destruct, (uint8_t *)self + 0x130);
    CALL(CanvasRef_Destruct, self->unknown_114);
    CALL(Surface_Destruct, &self->frame_32bit);
    CALL(Surface_Destruct, &self->frame);
    result = CALL(UnderHook_Destruct, self ? &self->hook : NULL);

    self->vtbl = ADDR(MovieBase_Vtable);
    return result;
}

/* method 0x30 of the object at 0x1a8 */
GAME_FN(0x54c010, THISCALL, uint32_t, Movie_InitStream, (Movie *self)) {
    uint32_t *stream = (uint32_t *)self->mm_stream;
    return CALL_STD(FIELD(uint32_t, *stream, 0x30), stream, 0, 0, 0);
}

/* reads a slot of a COM object's vtable */
static uint32_t Com_Slot(uint32_t com, uint32_t slot_offset) {
    return FIELD(uint32_t, FIELD(uint32_t, (void *)(uintptr_t)com, 0), slot_offset);
}

/* registers the video and audio streams with the DirectShow interfaces */
GAME_FN(0x54c030, THISCALL, uint32_t, Movie_AddStreams, (Movie *self)) {
    uint32_t mm_stream = self->mm_stream;
    CALL_STD(Com_Slot(mm_stream, 0x3c), mm_stream, Movie_MediaStreamObj, ADDR(Guid_IidDDrawMediaStream), 0, 0);

    mm_stream = self->mm_stream;
    CALL_STD(Com_Slot(mm_stream, 0x3c), mm_stream, 0, ADDR(Guid_IidDDrawStreamSample), 1, 0);

    mm_stream = self->mm_stream;
    CALL_STD(Com_Slot(mm_stream, 0), mm_stream, ADDR(Movie_IidIMultiMediaStream), &self->stream);

    uint32_t stream = self->stream;
    return CALL_STD(Com_Slot(stream, 0x10), stream, ADDR(Guid_IidDDrawMediaStream), &self->video);
}

typedef struct LocalRect LocalRect;

struct LocalRect {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
};
_Static_assert(offsetof(LocalRect, left) == 0 && offsetof(LocalRect, top) == 4 &&
               offsetof(LocalRect, right) == 8 && offsetof(LocalRect, bottom) == 0xc, "LocalRect");

/* creates the frame the movie is drawn into, sized to the video stream's format */
GAME_FN(0x54c0a0, THISCALL, uint32_t, Movie_CreateFrame, (Movie *self))
{
    uint32_t video = self->video;
    uint32_t video_vtbl = FIELD(uint32_t, video, 0);
    CALL_STD(FIELD(uint32_t, video_vtbl, 0), video, ADDR(Movie_IidIDirectDrawMediaStream), &self->ddraw_video);

    /* a format description, its size goes first */
    uint32_t desc[27];
    volatile uint32_t *word = (volatile uint32_t *)desc;
    for (int32_t i = 0; i < 27; ++i) {
        word[i] = 0;
    }
    word[0] = 0x6c;

    uint32_t format_obj = self->ddraw_video;
    uint32_t format_vtbl = FIELD(uint32_t, format_obj, 0);
    CALL_STD(FIELD(uint32_t, format_vtbl, 0x24), format_obj, desc, 0, 0, 0);

    uint32_t height = word[2];
    uint32_t width = word[3];
    self->frame_width = width;
    self->frame_height = height;

    volatile LocalRect rect;
    WIN32(SetRect, &rect, 0, 0, width, height);

    CALL(Surface_SetSystemMemory, &self->frame, 1);

    int32_t width_px = (int32_t)((uint32_t)rect.right - (uint32_t)rect.left);
    if (width_px > 0) {
        int32_t height_px = (int32_t)((uint32_t)rect.bottom - (uint32_t)rect.top);
        if (height_px > 0) {
            Surface *frame = &self->frame;
            CALL_THIS(FIELD(uint32_t, frame->vtbl, 0x68), frame,
                      self->frame_width, self->frame_height, 0);

            uint32_t ddraw_video = self->ddraw_video;
            uint32_t ddraw_vtbl = FIELD(uint32_t, ddraw_video, 0);

            uint32_t ddraw = CALL(Surface_GetDirectDraw, frame);

            ddraw_video = self->ddraw_video;
            CALL_STD(FIELD(uint32_t, ddraw_vtbl, 0x34), ddraw_video, ddraw, &rect, 1, &self->sample);

            CALL(Canvas_SetUseDib, FIELD(uint32_t, self, 0x11c), 1);

            uint32_t frame_height = self->frame_height;
            uint32_t ref_vtbl = FIELD(uint32_t, self->unknown_114, 0);
            uint32_t frame_width = self->frame_width;
            CALL_THIS(FIELD(uint32_t, ref_vtbl, 0x68), self->unknown_114, frame_width, frame_height, 0);

            self->active = 1;
            self->ready = 1;
            return 0;
        }
    }

    self->ready = 0;
    self->active = 0;
    return 0;
}

/* a virtual function of a COM object */
static uint32_t ComMethod(uint32_t object, uint32_t slot) {
    return FIELD(uint32_t, FIELD(uint32_t, object, 0), slot);
}

static void ReleaseText(char *text) {
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
}

/* Opens a movie: closes any open one, normalizes the file name into the wide path of the object and opens its streams. */
GAME_FN(0x54c1f0, THISCALL, uint32_t, Movie_Open, (Movie *self, const char *file_name)) {
    String path = {0};
    String name = {0};
    String temp = {0};
    uint8_t ansi_path[0x104];
    uint16_t wide_path[0x104];
    uint32_t audio;
    String *wide = (String *)self->path;   /* a std::wstring, laid out like a String */

    if (file_name == NULL)
        return 0xffffffff;
    VCALL(self, MOVIE_CLOSE);

    name.alloc = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, &name, 0);
    path.alloc = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, &path, 0);
    uint32_t name_length = 0;
    while (file_name[name_length] != '\0')
        name_length++;
    CALL(String_AssignN, &name, file_name, name_length);
    uint32_t normalized = CALL(Path_Normalize, &temp, &name);
    CALL(String_AssignSub, &path, normalized, 0, String_NoPosition);
    CALL(String_Tidy, &temp, 1);

    for (uint32_t i = 0; i < 0x104; i++)
        ((volatile uint8_t *)ansi_path)[i] = 0;
    const char *path_chars = path.text;
    if (path_chars == NULL)
        path_chars = (const char *)ADDR(String_Empty);
    WIN32(lstrcpyA, ansi_path, path_chars);
    for (uint32_t i = 0; i < 0x104; i++)
        wide_path[i] = 0;
    WIN32(MultiByteToWideChar, 0, 0, ansi_path, 0xffffffff, wide_path, 0x104);

    /* drop up to limit characters of the old path, then assign the new one */
    uint32_t limit = Movie_DefaultUseLimit;
    CALL(WideString_Unshare, wide);
    uint32_t old_length = wide->length;
    uint32_t count = old_length < limit ? old_length : limit;
    if (count != 0) {
        uint32_t chars = (uint32_t)wide->text;
        CALL(WideString_MoveChars, chars, chars + count * 2, old_length - count);
        uint32_t new_length = wide->length - count;
        if ((uint8_t)CALL(WideString_Reserve, wide, new_length, 0) != 0) {
            uint16_t *new_chars = (uint16_t *)wide->text;
            wide->length = new_length;
            new_chars[new_length] = 0;
        }
    }
    uint32_t wide_length = CALL(WideStr_Len, wide_path);
    CALL(WideString_Assign, wide, wide_path, wide_length);
    CALL(Movie_InitStream, self);

    if (FIELD(uint8_t, self, 0x179) == 0 || self->mm_stream == 0) {
        CALL(String_Tidy, &path, 1);
        CALL(String_Tidy, &name, 1);
        return 0xffffffff;
    }
    CALL(Movie_AddStreams, self);

    uint32_t wide_chars = (uint32_t)wide->text;
    if (wide_chars == 0)
        wide_chars = ADDR(Movie_DefaultWideString);   /* an empty wide text */
    uint32_t stream = self->mm_stream;
    if (CALL_STD(ComMethod(stream, 0x40), stream, wide_chars, 0) != 0) {
        VCALL(self, MOVIE_CLOSE);
        ReleaseText(path.text);
        char *name_text = name.text;
        String_Reset(&path);
        ReleaseText(name_text);
        return 0xffffffff;
    }
    CALL(Movie_CreateFrame, self);

    audio = ORIG_STACK(uint32_t, 0x24);
    stream = self->mm_stream;
    CALL_STD(ComMethod(stream, 0x34), stream, &audio);
    uint32_t filter = audio;
    CALL_STD(ComMethod(filter, 0x00), filter, 0x5deae0, &self->audio);
    if (self->audio != 0)
        self->has_audio = 1;
    else
        self->has_audio = 0;
    CALL_STD(ComMethod(filter, 0x08), filter);

    self->opened = 1;
    ReleaseText(path.text);
    char *name_text = name.text;
    String_Reset(&path);
    ReleaseText(name_text);
    return 0;
}

/* releases a COM object held in a field and clears the field */
static void Com_LetGo(uint32_t *field) {
    uint32_t com = *field;
    if (com != 0) {
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, com, 0), 8), com);
        *field = 0;
    }
}

/* stops the movie, resets its flags and releases up to five owned sub-objects */
GAME_FN(0x54c560, THISCALL, uint32_t, Movie_Close, (Movie *self)) {
    VCALL(self, MOVIE_PLAY);

    uint8_t *active_flag = (uint8_t *)VCALL(self, 0x48);
    *active_flag = 0;

    uint32_t sample = self->sample;
    self->opened = 0;
    self->ready = 0;
    self->has_audio = 0;

    if (sample != 0)
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, sample, 0), 0x1c), sample, 7, 0xffffffff);

    Com_LetGo(&self->sample);
    Com_LetGo(&self->ddraw_video);
    Com_LetGo(&self->audio);
    Com_LetGo(&self->video);
    Com_LetGo(&self->stream);

    return 0;
}

/* Stops the stream, rewinds it to the start and clears the play count. */
GAME_FN(0x54c610, THISCALL, int32_t, Movie_Stop, (Movie *self)) {
    if (self->stream == 0) {
        return -1;
    }

    uint32_t *vtbl = (uint32_t *)self->vtbl;
    CALL_THIS(vtbl[5], self);

    uint32_t stream = self->stream;
    uint32_t *stream_vtbl = *(uint32_t **)stream;
    CALL_STD(stream_vtbl[10], stream, 0, 0);

    stream = self->stream;
    stream_vtbl = *(uint32_t **)stream;
    CALL_STD(stream_vtbl[7], stream, 1);

    self->play_count = 0;
    return 0;
}

/* Counts the play down; at zero it restores the saved time and stops the stream. */
GAME_FN(0x54c660, THISCALL, uint32_t, Movie_Pause, (Movie *self)) {
    if (self->stream == 0) {
        return 0xffffffff;
    }

    uint32_t count = self->play_count;
    if (count == 0) {
        return 0;
    }
    count--;
    self->play_count = count;
    if (count != 0) {
        return 0;
    }

    uint32_t *vtbl = (uint32_t *)self->vtbl;
    if ((uint8_t)CALL_THIS(vtbl[7], self) != 0) {
        return 0;
    }

    uint32_t time_low = self->saved_time[0];
    uint32_t time_high = self->saved_time[1];

    vtbl = (uint32_t *)self->vtbl;
    CALL_THIS(vtbl[5], self);

    uint32_t stream = self->stream;
    uint32_t *stream_vtbl = *(uint32_t **)stream;
    CALL_STD(stream_vtbl[10], stream, time_low, time_high);

    stream = self->stream;
    stream_vtbl = *(uint32_t **)stream;
    CALL_STD(stream_vtbl[7], stream, 1);

    self->play_count = 0;
    return 0;
}

/* Starts playback: remembers the current time and sets the stream playing. */
GAME_FN(0x54c6e0, THISCALL, int32_t, Movie_Play, (Movie *self)) {
    if (self->stream == 0) {
        return -1;
    }

    int32_t count = (int32_t)self->play_count;
    self->play_count += (count > 0) - (count < 0);

    uint32_t *vtbl = (uint32_t *)self->vtbl;
    if ((uint8_t)CALL_THIS(vtbl[7], self) == 0) {
        return -1;
    }

    self->play_count = 1;

    uint32_t stream = self->stream;
    uint32_t *stream_vtbl = *(uint32_t **)stream;
    CALL_STD(stream_vtbl[8], stream, &self->saved_time[0]);

    stream = self->stream;
    stream_vtbl = *(uint32_t **)stream;
    CALL_STD(stream_vtbl[7], stream, 0);

    return 0;
}

/* Asks the stream for its state and reports whether it is the playing one. */
GAME_FN(0x54c760, THISCALL, uint32_t, Movie_IsPlaying, (Movie *self)) {
    uint32_t *slot = (uint32_t *)guest_frame();
    *slot = (uint32_t)self; /* the original's push ecx */

    uint32_t stream = self->stream;
    if (stream == 0) {
        return 0;
    }

    uint32_t result = CALL_STD(*(uint32_t *)(*(uint32_t *)stream + 0x18), stream, (uint32_t)slot);
    return (result & 0xffffff00u) | (uint32_t)(*slot == 1);
}

/* Sets the mode byte, reporting 1 when it already had that value. */
GAME_FN(0x54c790, THISCALL, uint32_t, Movie_SetModeByte, (Movie *self, uint32_t value)) {
    uint8_t mode = (uint8_t)value;
    if (self->mode_byte == mode) {
        return 1;
    }
    self->mode_byte = mode;
    return 0;
}

/* Returns the stream's 64-bit time divided by 10000, or -1 without a stream. */
GAME_FN(0x54c7c0, THISCALL, uint32_t, Movie_GetPosition, (Movie *self)) {
    uint32_t stream = self->stream;
    if (stream == 0) {
        return 0xffffffff;
    }

    uint32_t vtable = *(uint32_t *)stream;
    uint32_t *time = (uint32_t *)guest_frame();
    CALL_STD(*(uint32_t *)(vtable + 0x20), stream, (uint32_t)time);
    return CALL(Crt_DivideI64, time[0], time[1], 10000, 0);
}

/* Reads the volume from the audio control, or -1 without one. */
GAME_FN(0x54c800, THISCALL, uint32_t, Movie_GetVolume, (Movie *self)) {
    uint32_t *slot = (uint32_t *)guest_frame();
    *slot = (uint32_t)self; /* the original's push ecx */

    uint32_t audio = self->audio;
    if (audio == 0) {
        return 0xffffffff;
    }

    CALL_STD(*(uint32_t *)(*(uint32_t *)audio + 0x20), audio, (uint32_t)slot);
    return *slot;
}

/* sets the movie's volume through its audio interface, and remembers it when that worked */
GAME_FN(0x54c830, THISCALL, int32_t, Movie_SetVolume, (Movie *self, uint32_t volume)) {
    uint32_t audio = self->audio;
    if (audio == 0) {
        return -1;
    }
    uint32_t vtbl = *(uint32_t *)audio;
    int32_t result = (int32_t)CALL_THIS(*(uint32_t *)(vtbl + 0x1c), vtbl, audio, volume);
    if (result == 0) {
        self->volume = volume;
    }
    return result;
}

/* the stream's vtable, the slots this file calls. 0x18 reads the play state,
 * 0x1c sets it, 0x20 reads the current position and 0x28 moves to one */
typedef struct StreamVtable {
    uint32_t unknown_00[6];     /* 0x00 */
    uint32_t get_state;         /* 0x18 */
    uint32_t set_state;         /* 0x1c */
    uint32_t get_time;          /* 0x20 */
    uint32_t unknown_24;        /* 0x24 */
    uint32_t seek;              /* 0x28 */
} StreamVtable;

/* the stream interface: a vtable pointer */
typedef struct Stream {
    StreamVtable *vtable;
} Stream;

/* the movie's stream, or NULL when the movie is closed */
static Stream *movie_stream(Movie *self) {
    return (Stream *)(uintptr_t)self->stream;
}

/* seeks to position * 10000 on the stream, stopping it first and returning it to its old state */
GAME_FN(0x54c860, THISCALL, uint32_t, Movie_Seek, (Movie *self, int32_t position))
{
    Stream *stream = movie_stream(self);
    uint32_t state, current_time[2];

    if (stream == NULL) {
        return 0xffffffff;
    }

    CALL_STD(stream->vtable->get_state, stream, &state);

    stream = movie_stream(self);
    CALL_STD(stream->vtable->get_time, stream, current_time);

    stream = movie_stream(self);
    CALL_STD(stream->vtable->set_state, stream, 0u);

    stream = movie_stream(self);
    StreamVtable *vtable = stream->vtable;

    uint64_t units = GCALL_(guest_call64, CONV_STD, AT_Crt_Multiply64, position, position >> 31, 10000, 0);
    CALL_STD(vtable->seek, stream, (uint32_t)units, (uint32_t)(units >> 32));

    stream = movie_stream(self);
    CALL_STD(stream->vtable->get_time, stream, self->saved_time);

    stream = movie_stream(self);
    return CALL_STD(stream->vtable->set_state, stream, state);
}

/* reads the stream's 64-bit duration and returns it divided by 10000 */
GAME_FN(0x54c900, THISCALL, uint32_t, Movie_GetDuration, (Movie *self)) {
    uint32_t iface = self->stream;
    if (iface == 0) {
        return 0xffffffff;
    }

    uint32_t vtbl = *(uint32_t *)iface;
    uint32_t fn = *(uint32_t *)(vtbl + 0x24);
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL_THIS(fn, vtbl, iface, frame);

    uint32_t hi = *(uint32_t *)(frame + 4);
    uint32_t lo = *(uint32_t *)frame;
    return CALL(Crt_DivideI64, lo, hi, 10000, 0);
}

/* remembers where the frame gets drawn */
GAME_FN(0x54c940, THISCALL, uint32_t, Movie_SetPosition, (Movie *self, uint32_t x, uint32_t y)) {
    self->x = x;
    self->y = y;
    return x;
}

/* returns the frame surface; when the sample reports 0x40003 the film ended and the movie updates itself */
GAME_FN(0x54c960, THISCALL, uint32_t, Movie_UpdateFrame, (Movie *self)) {
    if (self->ready == 0) {
        return 0;
    }

    if ((VCALL(self, MOVIE_IS_PLAYING) & 0xff) != 0) {
        uint32_t sample = self->sample;
        uint32_t sample_vtbl = *(uint32_t *)sample;
        uint32_t rc = CALL_THIS(*(uint32_t *)(sample_vtbl + 0x18), sample_vtbl, sample, 0, 0, 0, 0);
        if (rc == 0x40003) {
            VCALL(self, MOVIE_PLAY);
        }
    }

    return (uint32_t)&self->frame;
}

/* draws the film's current frame on the display's back surface: stretched to the movie's size, keeping its
 * shape or not, or clipped and centered as it is */
GAME_FN(0x54c9b0, THISCALL, void, Movie_DrawFrame, (uint8_t *self, Display *dst)) {
    if (!dst || !next_frame(self)) return;
    Movie *movie = (Movie *)(self - 4);
    uint32_t from = CALL(Surface_GetDirectDraw, &movie->frame);
    struct rect part = { 0, 0, movie->frame_width, movie->frame_height };
    int w = movie->width, h = movie->height, x = 0, y = 0;
    if (movie->stretch) {
        frame_size(self, &w, &h, &x, &y);
        x += movie->x;
        y += movie->y;
        struct rect to = { x, y, x + w, y + h };
        uint32_t surface = CALL(Surface_GetDirectDraw, &dst->back);
        CALL_STD(VIRTUAL(surface, 0x14), surface, &to, from, &part, 0x1000000, 0);
        return;
    }
    if (part.right > w || part.bottom > h) {
        if (part.right > w) part.right = w;
        if (part.bottom > h) part.bottom = h;
    } else if (movie->center) {
        x = (w - part.right) / 2;
        y = (h - part.bottom) / 2;
    }
    uint32_t surface = CALL(Surface_GetDirectDraw, &dst->back);
    CALL_STD(VIRTUAL(surface, 0x1c), surface, movie->x + x, movie->y + y, from, &part, 0x10);
}

/* returns the embedded sub-object at this+0x114 (or NULL if inactive), refreshing its contents first */
GAME_FN(0x54cc70, THISCALL, uint32_t *, Movie_GetFrameSurface, (Movie *self)) {
    if (!self->ready) return NULL;
    if ((uint8_t)VCALL(self, MOVIE_IS_PLAYING)) {
        uint32_t sample = self->sample;
        uint32_t res = CALL_THIS(VIRTUAL(sample, 0x18), *(uint32_t *)sample, sample, 0, 0, 0, 0);
        if (res == 0x40003) {
            VCALL(self, MOVIE_PLAY);
            return (uint32_t *)self->unknown_114;
        }
        CALL(Surface_CopyTo32Bit, &self->frame, self->unknown_114, 0, 0, 0, 0, 0);
    }
    return (uint32_t *)self->unknown_114;
}

/* draws the movie like the normal frame drawing does, but as a picture on any drawing surface */
GAME_FN(0x54cce0, THISCALL, void, Movie_DrawFrameOn, (uint8_t *self, uint8_t *dst)) {
    if (!dst || !next_frame(self)) return;

    /* self is the Movie's own hook, the Movie itself starts one vtable word earlier */
    Movie *movie = (Movie *)(self - 4);
    uint8_t *frame = self + 0x110;
    CALL(Surface_CopyTo32Bit, &movie->frame, frame, 0, 0, 0, 0, 0);

    struct rect part = { 0, 0, movie->frame_width, movie->frame_height };
    int w = movie->width, h = movie->height;
    int x = 0, y = 0;
    int size[2];
    int *stretch = NULL;
    if (movie->stretch) {
        frame_size(self, &w, &h, &x, &y);
        size[0] = w;
        size[1] = h;
        stretch = size;
    } else if (part.right > w || part.bottom > h) {
        part.right = w;
        part.bottom = h;
    } else if (movie->center) {
        x = (w - part.right) / 2;
        y = (h - part.bottom) / 2;
    }
    DRAW_PART(dst + 4, frame, movie->x + x, movie->y + y, &part, stretch);
}

GAME_EMPTY_INIT(0x54d380, Movie_StaticInit1)

/* Moves this back from the hook base and deletes the movie. */
GAME_FN(0x54d3b0, THISCALL, uint32_t, Movie_DeleteFromHook, (uint32_t self, uint32_t flags)) {
    return CALL(Movie_Delete, self - 4, flags);
}

GAME_EMPTY_INIT(0x54d3c0, Movie_StaticInit2)
GAME_EMPTY_INIT(0x54d3f0, Movie_StaticInit3)
