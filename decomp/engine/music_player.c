/* Music: open, play, pause, fade, volume */
#include "../types/music.h"
#include "../types/music_player.h"

GAME_EMPTY_INIT(0x494820, MusicPlayer_StaticInit1)
GAME_EMPTY_INIT(0x494850, MusicPlayer_StaticInit2)

typedef struct MusicPlayerBase MusicPlayerBase;

struct MusicPlayerBase {
    uint32_t *vtbl; /* 0x00 */
};
_Static_assert(offsetof(MusicPlayerBase, vtbl) == 0, "MusicPlayerBase");

/* resets the object to its base vtable, and if the low flag bit is set, deletes it */
GAME_FN(0x494880, THISCALL, MusicPlayerBase *, MusicPlayer_DeleteBase, (MusicPlayerBase *self, uint32_t flags)) {
    self->vtbl = (uint32_t *)ADDR(MovieBase_Vtable);
    if (flags & 1) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return self;
}

/* assigns the first count bytes of from to s, following the sharing rules of std::string */
static void assign(String *s, const char *from, uint32_t count)
{
    if (count > 0xfffffffd) CALL(String_ThrowLengthError);
    uint8_t *users = (uint8_t *)s->text - 1;
    if (s->text && *users && *users != 0xff) {
        if (!count) {
            --*users;
            String_Reset(s);
            return;
        }
        CALL(String_Grow, s, count);
    } else if (!count) {
        CALL(String_Tidy, s, 1);
        return;
    } else if (s->room > 0x1f || s->room < count) {
        CALL(String_Tidy, s, 1);
        CALL(String_Grow, s, count);
    }
    __builtin_memcpy(s->text, from, count);
    s->length = count;
    s->text[count] = 0;
}

/* stops the current music, opens name for it and remembers the name; 1 when that failed */
GAME_FN(0x4948a0, THISCALL, uint32_t, MusicPlayer_Open, (MusicPlayer *self, const char *name))
{
    VCALL(self, MUSICPLAYER_STOP);
    void *music = self->music.ptr;
    uint32_t music_vtbl = FIELD(uint32_t, music, 0);
    uint32_t mode = VCALL(self, MUSICPLAYER_IS_LOOPING);
    uint8_t opened = CALL_THIS(FIELD(uint32_t, music_vtbl, 0), music, name, mode);
    uint32_t count = 0;
    while (name[count]) count++;
    assign(&self->name, name, count);
    VCALL(self, MUSICPLAYER_SET_POSITION, 0);
    return !opened;
}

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

/* resumes a paused player: refuses while it is playing or not paused, then rewinds the Music object and clears the pause state */
GAME_FN(0x494a60, FASTCALL, uint32_t, MusicPlayer_Resume, (MusicPlayer *self, uint32_t arg)) {
    uint32_t *vtbl = (uint32_t *)self->vtbl;
    if ((uint8_t)CALL_FAST(vtbl[MUSICPLAYER_IS_PLAYING / 4], self, arg) != 0) {
        return 99;
    }
    if ((uint8_t)VCALL(self, MUSICPLAYER_IS_PAUSED) == 0) {
        return 99;
    }

    VCALL(self->music.ptr, MUSIC_STOP, 0);
    VCALL(self->music.ptr, MUSIC_SET_START_MS, self->paused_at);
    self->playing = (uint8_t)VCALL(self->music.ptr, MUSIC_PLAY);
    VCALL(self->music.ptr, MUSIC_SET_VOLUME, self->volume);

    uint8_t playing = self->playing;
    self->paused = 0;
    self->paused_at = 0;
    return playing == 0;
}

/* tells the Music object that its file went away, through vtable slot 0x30 */
static uint32_t MusicPlayer_Notify(MusicPlayer *player)
{
    uint32_t *music = (uint32_t *)player->music.ptr;
    uint32_t vtable = *(uint32_t *)music;
    return CALL_THIS(((uint32_t *)vtable)[12], music);
}

/* stops the music and resets the name to the blank text */
GAME_FN(0x494ad0, THISCALL, uint32_t, MusicPlayer_Close, (MusicPlayer *player))
{
    uint32_t length;
    String *name;
    uint32_t text;
    uint32_t room;
    uint32_t i, j, words;
    uint8_t refcount;
    const uint8_t *blank;
    uint8_t *dst;

    VCALL(player, MUSICPLAYER_STOP);

    blank = (const uint8_t *)ADDR(String_Blank);
    length = 0;
    while (blank[length] != 0) {
        length++;
    }

    if (length > 0xfffffffdU) {
        CALL(String_ThrowLengthError);
    }

    name = &player->name;
    text = (uint32_t)name->text;

    if (text != 0) {
        refcount = *(uint8_t *)(text - 1);
        if (refcount != 0 && refcount != 0xff) {
            if (length == 0) {
                *(uint8_t *)(text - 1) = (uint8_t)(refcount - 1);
                CALL(String_Tidy, name, 0);
                return MusicPlayer_Notify(player);
            }
            CALL(String_Grow, name, length);
            goto copy;
        }
    }

    if (length == 0) {
        CALL(String_Tidy, name, 1);
        return MusicPlayer_Notify(player);
    }

    room = name->room;
    if (room > 0x1fU || room < length) {
        CALL(String_Tidy, name, 1);
        CALL(String_Grow, name, length);
    }

copy:
    dst = (uint8_t *)name->text;
    words = length >> 2;
    for (i = 0; i < words; i++) {
        *(uint32_t *)(dst + (i << 2)) = *(const uint32_t *)(blank + (i << 2));
    }
    j = length & 3U;
    for (i = 0; i < j; i++) {
        dst[(words << 2) + i] = blank[(words << 2) + i];
    }

    text = (uint32_t)name->text;
    name->length = length;
    *(uint8_t *)(text + length) = 0;
    return MusicPlayer_Notify(player);
}

/* pauses playback, remembering the position */
GAME_FN(0x494ba0, THISCALL, uint32_t, MusicPlayer_Pause, (MusicPlayer *self)) {
    if ((uint8_t)VCALL(self, MUSICPLAYER_IS_PLAYING) == 0) {
        return 99;
    }
    if ((uint8_t)VCALL(self, MUSICPLAYER_IS_PAUSED) != 0) {
        return 99;
    }

    void **music_vtbl = *(void ***)self->music.ptr;
    self->paused_at = CALL_THIS(music_vtbl[9], self->music.ptr);

    music_vtbl = *(void ***)self->music.ptr;
    uint8_t result = (uint8_t)CALL_THIS(music_vtbl[2], self->music.ptr, 0);

    music_vtbl = *(void ***)self->music.ptr;
    CALL_THIS(music_vtbl[15], self->music.ptr, self->paused_at);

    self->playing = 0;
    self->paused = 1;
    return result == 0;
}

GAME_FN(0x494c00, THISCALL, uint8_t, MusicPlayer_IsPaused, (MusicPlayer *self)) {
    return self->paused;
}

/* Fades the streaming Music down over 25 timer ticks, sends it to silence, restores the volume,
 * clears the playing and paused flags and returns the probe result's low byte */
GAME_FN(0x494c10, THISCALL, uint32_t, MusicPlayer_FadeOutAndStop, (MusicPlayer *self)) {
    uint32_t *timer = (uint32_t *)&ORIG_STACK(uint32_t, 0x10);
    uint32_t start_volume = VCALL(self, MUSICPLAYER_GET_VOLUME);
    uint32_t fade_step = (uint32_t)((int32_t)(start_volume + 10000u) / 25);

    CALL(Timer_Construct, timer);
    CALL(Timer_Reset, timer);
    for (uint32_t elapsed = 0; (int32_t)elapsed < 25; elapsed = CALL(Timer_GetElapsed, timer)) {
        void *music = self->music.ptr;
        VCALL(music, 0x20, start_volume - elapsed * fade_step);
    }
    void *music = self->music.ptr;
    VCALL(music, 0x20, -10000);
    music = self->music.ptr;
    uint32_t result = VCALL(music, 0x08, 0) & 0xffu;
    music = self->music.ptr;
    VCALL(music, 0x20, start_volume);
    self->playing = 0;
    self->paused = 0;
    music = self->music.ptr;
    VCALL(music, 0x3c, 0);
    CALL(Timer_Destroy, timer);
    return result;
}

/* Also wraps the position when the stream drifts past the end. */
GAME_FN(0x494cf0, THISCALL, uint32_t, MusicPlayer_IsPlaying, (MusicPlayer *self)) {
    uint32_t looping = VCALL(self, MUSICPLAYER_IS_LOOPING);
    uint32_t playing = self->playing;

    if ((looping & 0xffu) != 0) {
        return (looping & 0xffffff00u) | playing;
    }
    if (playing == 0) {
        return looping & 0xffffff00u;
    }

    guest_shift(-4);   /* edi is only saved from here on */
    int32_t duration = (int32_t)VCALL(self, MUSICPLAYER_GET_DURATION);
    void *music = self->music.ptr;
    int32_t position = (int32_t)VCALL(music, 0x24);
    int32_t diff = duration - position;
    uint32_t result = (uint32_t)position;

    if (diff >= -100 && diff <= 100) {
        VCALL(self, MUSICPLAYER_STOP);
        music = self->music.ptr;
        result = VCALL(music, 0x3c, duration);
    }
    return (result & 0xffffff00u) | self->playing;
}

GAME_FN(0x494d40, THISCALL, uint8_t, MusicPlayer_IsLooping, (MusicPlayer *self)) {
    return self->looping;
}

/* Stores the flag and forwards it to the streaming Music object */
GAME_FN(0x494d50, THISCALL, uint32_t, MusicPlayer_SetLooping, (MusicPlayer *self, uint32_t value)) {
    self->looping = (uint8_t)value;
    void *music = self->music.ptr;
    VCALL(music, 0x44, value);
    return 0;
}

/* While paused the position saved at pausing time is reported, otherwise the Music object is asked */
GAME_FN(0x494d70, THISCALL, uint32_t, MusicPlayer_GetPosition, (MusicPlayer *self)) {
    if ((uint8_t)VCALL(self, MUSICPLAYER_IS_PLAYING) != 0) {
        void *music = self->music.ptr;
        return VCALL(music, 0x24);
    }
    if ((uint8_t)VCALL(self, MUSICPLAYER_IS_PAUSED) != 0) {
        return self->paused_at;
    }
    void *music = self->music.ptr;
    return VCALL(music, 0x40);
}

/* the extra 0 args stand in for the saved ebx the original pushes before its later calls */
GAME_FN(0x494da0, THISCALL, uint32_t, MusicPlayer_SetPosition, (MusicPlayer *self, int32_t value)) {
    int32_t duration = (int32_t)VCALL(self, MUSICPLAYER_GET_DURATION);
    if (value > duration) {
        value = (int32_t)VCALL(self, MUSICPLAYER_GET_DURATION);
    }
    if (value < 0) {
        value = 0;
    }
    if ((uint8_t)VCALL(self, MUSICPLAYER_IS_PAUSED) != 0) {
        self->paused_at = value;
        return 0;
    }
    uint8_t was_playing = (uint8_t)VCALL(self, MUSICPLAYER_IS_PLAYING, 0);
    VCALL(self, MUSICPLAYER_STOP, 0);
    void *music = self->music.ptr;
    VCALL(music, 0x3c, value, 0);
    if (was_playing != 0) {
        return VCALL(self, MUSICPLAYER_PLAY);
    }
    return 0;
}

/* forwards to the Music object's duration method */
GAME_FN(0x494e00, THISCALL, uint32_t, MusicPlayer_GetDuration, (MusicPlayer *player)) {
    void *music = (void *)(uintptr_t)FIELD(uint32_t, player, 0x8);
    uint32_t vtbl = FIELD(uint32_t, music, 0);
    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x18);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, music);
}

/* stores the volume and passes it on to the Music object */
GAME_FN(0x494e10, THISCALL, uint32_t, MusicPlayer_SetVolume, (MusicPlayer *player, uint32_t volume)) {
    player->volume = volume;
    return VCALL(player->music.ptr, 0x20, volume);
}

/* asks the Music object for its current volume */
GAME_FN(0x494e30, THISCALL, uint32_t, MusicPlayer_GetVolume, (MusicPlayer *self)) {
    return VCALL(self->music.ptr, 0x1c);
}

/* Joins the player's factory reference with the caller's copy, hands a fresh copy of it to the
 * Music object, and lets go of the caller's copy. */
GAME_FN(0x494e40, THISCALL, void, MusicPlayer_SetFactory, (MusicPlayer *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)) {
    uint32_t handoff[4];
    uint8_t *frame = (uint8_t *)guest_frame();
    /* the caller passed the new factory reference by value; its four words sit in the stack frame */
    volatile uint32_t *caller = (volatile uint32_t *)(frame + 0x20);
    volatile uint32_t *temp = handoff;
    SharedRef *factory = &self->factory;

    if (factory != (SharedRef *)caller) {
        /* let go of the factory the player held before, then take over the caller's ring slot */
        uint32_t vtbl = factory->vtbl;
        CALL_THIS(*(uint32_t *)(vtbl + 4), factory);

        if (caller[2] != 0) {
            factory->next = (SharedRef *)caller;
            SharedRef *prev = (SharedRef *)caller[3];
            factory->prev = prev;
            prev->next = factory;
            caller[3] = (uint32_t)factory;
        }
        factory->obj = (void *)caller[1];
    }

    /* a temporary reference to hand over; the game also leaves its address in the frame slot */
    *(volatile uint32_t *)(frame + 0xc) = (uint32_t)temp;
    temp[0] = ADDR(AudioFactoryRef_Vtable);
    if (factory->next != NULL) {
        temp[2] = (uint32_t)factory;
        SharedRef *prev = factory->prev;
        temp[3] = (uint32_t)prev;
        prev->next = (SharedRef *)temp;
        factory->prev = (SharedRef *)temp;
    } else {
        temp[2] = 0;
        temp[3] = 0;
    }
    temp[1] = (uint32_t)factory->obj;

    {
        uint32_t music = CALL(SharedRef_GetObject, &self->music);
        uint32_t vtbl = *(uint32_t *)music;
        /* slot 0x34 of the Music object's own vtable */
        CALL_THIS(*(uint32_t *)(vtbl + 0x34), (uint8_t *)music,
                  temp[0], temp[1], temp[2], temp[3]);
    }

    /* the caller's copy of the reference goes away */
    caller[0] = ADDR(AudioFactoryRef_Vtable);
    {
        SharedRef *next = (SharedRef *)caller[2];
        if (next != NULL) {
            if (next == (SharedRef *)caller) {
                uint32_t obj = caller[1];
                if (obj != 0) {
                    uint32_t vtbl = *(uint32_t *)obj;
                    CALL_THIS(*(uint32_t *)vtbl, (uint8_t *)obj, 1);
                }
            } else {
                /* caller is volatile, so its words are read again here just as the original does */
                SharedRef *prev = (SharedRef *)caller[3];
                next->prev = prev;
                prev = (SharedRef *)caller[3];
                next = (SharedRef *)caller[2];
                prev->next = next;
            }
        }
    }
}

/* Fills in a new audio factory reference and links it into the player's factory ring. */
GAME_FN(0x494f50, THISCALL, SharedRef *, MusicPlayer_GetFactory, (MusicPlayer *self, SharedRef *ref)) {
    SharedRef *factory = &self->factory;

    ref->vtbl = ADDR(AudioFactoryRef_Vtable);
    SHARED_REF_JOIN(ref, factory)
    return ref;
}

GAME_DELETE(0x494fa0, MusicPlayer_Delete, MusicPlayer_Destruct)

/* releases a circular-list shared pointer at p (obj at +4, next at +8, prev at +0xc) */
static void SharedRef_Release_inl(SharedRef *ref) {
    uint8_t *p = (uint8_t *)ref;
    uint32_t next = FIELD(uint32_t, p, 8);
    if (next != 0) {
        if (next == (uint32_t)p) {
            uint32_t obj = (uint32_t)ref->obj;
            if (obj != 0) {
                VCALL(obj, 0, 1);
            }
        } else {
            uint32_t prev = FIELD(uint32_t, p, 0xc);
            FIELD(uint32_t, next, 0xc) = prev;
            FIELD(uint32_t, FIELD(uint32_t, p, 0xc), 8) = FIELD(uint32_t, p, 8);
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
}

/* destroys a music player: stops it, closes its music, drops the data and factory references
 * and clears the name */
GAME_FN(0x494fc0, THISCALL, void, MusicPlayer_Destruct, (MusicPlayer *self)) {
    String *name = &self->name;
    const uint8_t *blank = &String_Blank;

    self->vtbl = ADDR(MusicPlayer_Vtable);
    CALL_THIS(MusicPlayer_Vtable[MUSICPLAYER_STOP / 4], self);

    uint32_t len = 0;
    while (blank[len] != 0) len++;

    if ((uint8_t)CALL(String_Reserve, name, len, 1) != 0) {
        uint8_t *dst = (uint8_t *)name->text;
        for (uint32_t i = 0; i < len; i++) dst[i] = blank[i];
        CALL(String_SetLength, name, len);
    }

    {
        uint32_t music = (uint32_t)self->music.ptr;
        VCALL(music, MUSIC_CLOSE);
    }

    self->data.vtbl = ADDR(MusicDataRef_Vtable);
    SharedRef_Release_inl(&self->data);
    self->data.vtbl = ADDR(BaseRef_Vtable);

    char *text = name->text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    String_Reset(name);

    self->factory.vtbl = ADDR(AudioFactoryRef_Vtable);
    SharedRef_Release_inl(&self->factory);
    self->factory.vtbl = ADDR(BaseRef_Vtable);

    if (self->music.owns != 0) {
        void *music = self->music.ptr;
        if (music != NULL) {
            VCALL(music, MUSIC_DELETE, 1);
        }
    }
    self->vtbl = ADDR(MovieBase_Vtable);
}

/* if flagged active and holding an object, call its virtual disposing method (vtable+0x2c) with 1 */
GAME_FN(0x495170, THISCALL, void, OwnedPtr_DeleteMusic, (OwnedPtr *self)) {
    if (self->owns != 0 && self->ptr != NULL) {
        void *obj = self->ptr;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x2c), obj, 1);
    }
}
