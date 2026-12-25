/* DirectSound sounds */
#include "../types/audio_reader.h"
#include "../types/direct_input.h"
#include "../types/sound.h"

/* runs one setup step, then tail-calls the next routine */
GAME_FN(0x55dd80, CDECLCALL, uint32_t, SoundSet_StaticInit, (void)) {
    CALL(SoundSet_ConstructGlobal);
    return CALL(SoundSet_AtExit);
}

/* passes two adjacent scratch bytes to a thiscall helper */
GAME_FN(0x55dd90, CDECLCALL, uint32_t, SoundSet_ConstructGlobal, (void)) {
    uint8_t guard[2];
    guard[0] = ORIG_STACK(uint8_t, 0x2);
    guard[1] = ORIG_STACK(uint8_t, 0x3);
    return CALL(SoundSet_Construct, &Sound_Set, &guard[1], &guard[0]);
}

/* registers the static destructor with the C library's atexit */
GAME_FN(0x55ddb0, CDECLCALL, uint32_t, SoundSet_AtExit, (void)) {
    return CALL(Exit_Register, AT_SoundSet_StaticDestruct);
}

/* one-time teardown of the global sound set */
GAME_FN(0x55ddc0, THISCALL, void, SoundSet_StaticDestruct, (uint32_t self)) {
    uint8_t done = Sound_SetReady;

    if (done & 1)
        return;
    Sound_SetReady = done | 1;

    uint32_t scratch = ADDR(Sound_Set);

    uint32_t *head = (uint32_t *)Sound_SetHead;
    uint32_t first = *head;
    CALL(SoundSet_EraseRange, &Sound_Set, &scratch, first, head);

    head = (uint32_t *)Sound_SetHead;
    CALL(Mem_Free, head);
    Sound_SetHead = 0;
    Sound_SetCount = 0;

    CALL(CritSec_Enter, (uint32_t)&scratch);

    if (--Sound_SetNilUsers == 0) {
        CALL(Mem_Free, Sound_SetNil);
        Sound_SetNil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, (uint32_t)&scratch);
}

/* constructor: resets the fields, shares the global DirectSound singleton, joins the sound set
 * and hangs an AudioReaderFactory onto the source ring */
GAME_FN(0x55de50, THISCALL, uint32_t, Sound_Construct, (Sound *self)) {
    SharedRef *source = &self->source;

    self->name.alloc = 0;
    self->name.text = NULL;
    self->name.length = 0;
    self->name.room = 0;
    source->obj = NULL;
    source->vtbl = ADDR(AudioFactoryRef_Vtable);
    source->prev = NULL;
    source->next = NULL;
    self->vtbl = ADDR(Sound_Vtable);

    uint32_t users = DirectSound_Users;
    DirectSound_Users = users + 1;
    if (users == 0) {
        if (DirectSound_Owned != 0) {
            DirectSound *old = (DirectSound *)CALL(OwnedPtr_Detach, ADDR(DirectSound_Owned));
            if (old != NULL)
                VCALL(old, 4, 1);
        } else {
            DirectSound_Owned = 0;
            DirectSound_Object = 0;
        }
        DirectSound *object = (DirectSound *)CALL(Mem_Alloc, sizeof(DirectSound));
        if (object != 0)
            object = (DirectSound *)CALL(DirectSound_Construct, object);
        DirectSound_Object = (uint32_t)object;
        DirectSound_Owned = 1;
    }

    self->buffer = 0;
    self->delay = 0;
    self->bytes_per_second = 0;

    uint32_t key = (uint32_t)self;
    uint32_t outbuf[2];
    CALL(SoundSet_Insert, &Sound_Set, outbuf, &key);

    VCALL(source, 4);

    uint32_t *factory = (uint32_t *)CALL(Mem_Alloc, 4);
    if (factory != NULL)
        *factory = ADDR(AudioReaderFactory_Vtable);
    source->obj = (void *)factory;
    source->prev = source;
    source->next = source;

    self->looping = 0;
    return (uint32_t)self;
}

/* Word access to the string temporary (0x00 alloc, 0x04 text, 0x08 length, 0x0c room).
 * The volatile keeps every read and write at the place the original has it. */
static uint32_t Temp_Word_Read(const uint32_t *obj, uint32_t off) {
    return *(const volatile uint32_t *)((const uint8_t *)obj + off);
}

static void Temp_Word_Write(uint32_t *obj, uint32_t off, uint32_t val) {
    *(volatile uint32_t *)((uint8_t *)obj + off) = val;
}

/* Builds a std::string temporary from src and passes it by value to the sound list's Load method. */
GAME_FN(0x55df80, THISCALL, uint32_t, Sound_LoadByName, (uint32_t *self, uint8_t *src)) {
    /* src and self sit in argument slots that every string call may disturb, so they are
     * kept in memory and re-read from there each time, as the original does */
    uint32_t obj[4];
    uint8_t *volatile src_slot = src;
    uint32_t *volatile self_slot = self;
    uint8_t *scan;
    uint8_t *text;
    uint8_t *dst;
    uint8_t *from;
    uint32_t remaining;
    uint32_t len;
    uint32_t room;
    uint32_t words;
    uint32_t rest;
    uint32_t i;
    uint32_t offset;
    uint32_t word;
    uint32_t vtbl;
    uint32_t *vtable;
    uint32_t *owner;
    uint8_t ch;

    obj[0] = 0;
    obj[1] = 0;
    obj[2] = 0;
    obj[3] = 0;
    Temp_Word_Write(obj, 0, 0);
    Temp_Word_Write(obj, 4, 0);
    Temp_Word_Write(obj, 8, 0);
    Temp_Word_Write(obj, 12, 0);
    /* the empty allocator byte ends up holding the low byte of src */
    *((volatile uint8_t *)obj + 0) = (uint8_t)(uint32_t)src_slot;

    /* counted scan for the terminating zero, the way strlen counts */
    remaining = 0xffffffffu;
    scan = src_slot;
    for (;;) {
        if (remaining == 0) break;
        remaining--;
        ch = *scan++;
        if (ch == 0) break;
    }
    len = (~remaining) - 1u;

    if (len > 0xfffffffdU) {
        CALL(String_ThrowLengthError);
    }

    text = (uint8_t *)Temp_Word_Read(obj, 4);
    if (text != 0) {
        ch = *(text - 1);
        if (ch != 0 && ch != 0xff) {
            if (len != 0) goto L_alloc_copy;
            ch = (uint8_t)(ch - 1);
            *(text - 1) = ch;
            CALL(String_Tidy, obj, 0u);
            goto L_notify;
        }
    }

    if (len == 0) {
        CALL(String_Tidy, obj, 1u);
        goto L_notify;
    }

    room = Temp_Word_Read(obj, 12);
    if (room > 0x1fu || room < len) {
        CALL(String_Tidy, obj, 1u);
        goto L_alloc_copy;
    }
    goto L_copy;

L_alloc_copy:
    CALL(String_Grow, obj, len);

L_copy:
    dst = (uint8_t *)Temp_Word_Read(obj, 4);
    from = src_slot;
    words = len >> 2;
    for (i = 0; i < words; i++) {
        offset = i << 2;
        word = (uint32_t)from[offset]
             | ((uint32_t)from[offset + 1] << 8)
             | ((uint32_t)from[offset + 2] << 16)
             | ((uint32_t)from[offset + 3] << 24);
        dst[offset] = (uint8_t)word;
        dst[offset + 1] = (uint8_t)(word >> 8);
        dst[offset + 2] = (uint8_t)(word >> 16);
        dst[offset + 3] = (uint8_t)(word >> 24);
    }
    rest = len & 3u;
    for (i = 0; i < rest; i++) {
        dst[(len & ~3u) + i] = from[(len & ~3u) + i];
    }
    Temp_Word_Write(obj, 8, len);
    dst[len] = 0;

L_notify:
    owner = self_slot;
    vtbl = *(volatile uint32_t *)owner;
    vtable = (uint32_t *)vtbl;
    return CALL_THIS(vtable[0x11], owner,
        Temp_Word_Read(obj, 0),
        Temp_Word_Read(obj, 4),
        Temp_Word_Read(obj, 8),
        Temp_Word_Read(obj, 12));
}

/* tail-dispatches the virtual unload slot, forwarding ECX, EDX and the stack argument */
GAME_FN(0x55e070, FASTCALL, uint32_t, Sound_CallUnload, (Sound *self, uint32_t edx_arg, uint32_t stack_arg)) {
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, self, 0), SOUND_UNLOAD);
    return CALL_FAST(fn, self, edx_arg, stack_arg);
}

GAME_FN(0x55e080, THISCALL, uint8_t, Sound_IsLooping, (Sound *self)) {
    return self->looping;
}

GAME_FN(0x55e0a0, THISCALL, uint32_t, Sound_GetDuration, (Sound *self)) {
    return self->duration_ms;
}

/* Moves a shared reference passed by value into the sound's source */
GAME_FN(0x55e0b0, THISCALL, uint32_t, Sound_SetSource,
        (Sound *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)) {
    /* arg1..arg4 are the reference itself: it can be on the same ring, so it's read again after each write */
    volatile SharedRef *given = STACK_ARGS(SharedRef, 0);
    volatile SharedRef *source = &self->source;
    uint32_t next;
    uint32_t obj;

    if (source != given) {
        uint32_t vtbl = source->vtbl;
        CALL_THIS(((uint32_t *)vtbl)[1], (uint32_t *)source);
        next = (uint32_t)given->next;
        if (next != 0) {
            source->next = (SharedRef *)given;
            uint32_t prev = (uint32_t)given->prev;
            source->prev = (SharedRef *)prev;
            ((uint32_t *)prev)[2] = (uint32_t)source;
            next = (uint32_t)given->next;
            given->prev = (SharedRef *)source;
        }
        obj = (uint32_t)given->obj;
        source->obj = (void *)obj;
    } else {
        obj = (uint32_t)given->obj;
        next = (uint32_t)given->next;
    }

    given->vtbl = ADDR(AudioFactoryRef_Vtable);
    if (next != 0) {
        if (next == (uint32_t)given) {
            if (obj != 0)
                return CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, 1);
        } else {
            *(volatile uint32_t *)(next + 0xc) = (uint32_t)given->prev;
            uint32_t prev = (uint32_t)given->prev;
            next = (uint32_t)given->next;
            *(volatile uint32_t *)(prev + 8) = next;
        }
    }
    return next;
}

/* hands out the shared reference at this+0x28 as a new node linked into its ring */
GAME_FN(0x55e170, THISCALL, uint32_t, Sound_GetSource, (Sound *sound, SharedRef *node)) {
    node->vtbl = ADDR(AudioFactoryRef_Vtable);
    if (sound->source.next != 0) {
        node->next = &sound->source;
        SharedRef *last = sound->source.prev;
        node->prev = last;
        last->next = node;
        sound->source.prev = node;
        node->obj = sound->source.obj;
    } else {
        node->next = 0;
        node->prev = 0;
        node->obj = sound->source.obj;
    }
    return (uint32_t)node;
}

GAME_DELETE(0x55e1c0, Sound_Delete, Sound_Destruct)

/* destructor: unregisters from the sound set, drops the shared DirectSound object, the source
 * reference and the name */
GAME_FN(0x55e1e0, THISCALL, void, Sound_Destruct, (Sound *sound)) {
    uint32_t key;
    uint32_t count;
    uint32_t lower;
    uint32_t upper;
    uint32_t *upper_ptr;
    uint32_t *lower_ptr;
    uint32_t first;
    uint32_t last;
    SharedRef *source;
    uint32_t next;

    sound->vtbl = ADDR(Sound_Vtable);
    CALL(Sound_Unload, sound);
    key = (uint32_t)sound;
    upper_ptr = (uint32_t *)CALL(SoundSet_StoreUpperBound, ADDR(Sound_Set), (uint32_t)&upper, (uint32_t)&key);
    lower_ptr = (uint32_t *)CALL(SoundSet_StoreLowerBound, ADDR(Sound_Set), (uint32_t)&lower, (uint32_t)&key);
    last = *upper_ptr;
    first = *lower_ptr;
    count = 0;
    CALL(SoundSet_Distance, first, last, (uint32_t)&count, lower);
    {
        uint32_t erased;
        CALL(SoundSet_EraseRange, ADDR(Sound_Set), (uint32_t)&erased, first, last);
    }

    DirectSound_Users = DirectSound_Users - 1;
    if (DirectSound_Users == 0) {
        uint8_t owned = DirectSound_Owned;
        DirectSound_Owned = 0;
        if (owned == 0) {
            DirectSound_Object = 0;
        } else {
            uint32_t *object = (uint32_t *)DirectSound_Object;
            DirectSound_Object = 0;
            if (object != NULL) {
                CALL_THIS(((uint32_t *)*object)[1], object, 1);
            }
        }
    }

    source = &sound->source;
    source->vtbl = ADDR(AudioFactoryRef_Vtable);
    next = (uint32_t)source->next;
    if (next != 0) {
        if (next == (uint32_t)source) {
            uint32_t *object = (uint32_t *)source->obj;
            if (object != NULL) {
                CALL_THIS(((uint32_t *)*object)[0], object, 1);
            }
        } else {
            ((SharedRef *)next)->prev = source->prev;
            source->prev->next = source->next;
        }
        source->prev = 0;
        source->next = 0;
    }
    source->obj = 0;
    source->vtbl = ADDR(BaseRef_Vtable);

    next = FIELD(uint32_t, sound, 0xc);
    if (next != 0) {
        uint8_t users = FIELD(uint8_t, next - 1, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, next - 1);
        } else {
            FIELD(uint8_t, next - 1, 0) = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, sound, 0xc) = 0;
    FIELD(uint32_t, sound, 0x10) = 0;
    FIELD(uint32_t, sound, 0x14) = 0;

    sound->vtbl = ADDR(MovieBase_Vtable);
}

static void ReleaseText(uint32_t p) {
    uint8_t c = FIELD(uint8_t, p, -1);
    if (c == 0 || c == 0xff) {
        CALL(Mem_Free, p - 1);
    } else {
        FIELD(uint8_t, p, -1) = (uint8_t)(c - 1);
    }
}

/* low 32 bits of (n * 1000) / d using 64-bit intermediate, d unsigned */
static uint32_t MulDiv1000(uint32_t n, uint32_t d) {
    uint32_t a = n & 0xffff, b = n >> 16;
    uint32_t p0 = a * 1000, p1 = b * 1000;
    uint32_t lo = n * 1000;
    uint32_t hi = (p1 + (p0 >> 16)) >> 16;
    uint32_t r = 0, q = 0;
    int i;
    for (i = 63; i >= 0; i--) {
        uint32_t bit = (i >= 32) ? ((hi >> (i - 32)) & 1) : ((lo >> i) & 1);
        uint32_t carry = r >> 31;
        r = (r << 1) | bit;
        if (carry || r >= d) {
            r -= d;
            if (i < 32) q |= (1u << i);
        }
    }
    return q;
}

enum { DSOUND_CREATE_BUFFER = 0x0c, DSOUND_DUPLICATE_BUFFER = 0x14 };

enum { DSBUFFER_GET_FORMAT = 0x14, DSBUFFER_LOCK = 0x2c, DSBUFFER_UNLOCK = 0x4c, DSBUFFER_RESTORE = 0x50 };

#define DSERR_BUFFERLOST 0x88780096u

/* Makes the DirectSound buffer for the named sound, sharing that of a sound already loaded from the same file. */
GAME_FN(0x55e340, THISCALL, uint32_t, Sound_Load, (uint32_t self, uint32_t name_alloc, uint32_t name_text, uint32_t name_length, uint32_t name_room)) {
    uint32_t stored = (uint32_t)&((Sound *)self)->name;
    uint32_t name = (uint32_t)STACK_ARGS(uint32_t, 0);
    volatile uint32_t data_size = 0;
    volatile uint32_t node;
    volatile uint32_t samples = 0;
    uint32_t filename[4];
    uint32_t message[4];
    uint32_t desc[5];
    uint32_t format[5];
    uint32_t filename_at = (uint32_t)filename;
    uint32_t n, len, e, p, r, i, object, buffer, device, stream, duration, npos;

    if (((DirectSound *)DirectSound_Object)->com == 0) goto fail;

    VCALL(self, SOUND_UNLOAD);
    n = String_NoPosition;
    CALL(Str_Unshare, stored);
    len = ((String *)stored)->length;
    if (len < n) n = len;
    if (n != 0) {
        p = *(uint32_t *)&((String *)stored)->text;
        CALL(Mem_MoveBytes, p, p + n, len - n);
        e = ((String *)stored)->length - n;
        if ((uint8_t)CALL(String_Reserve, stored, e, 0)) {
            ((String *)stored)->length = e;
            FIELD(uint8_t, *(uint32_t *)&((String *)stored)->text, e) = 0;
        }
    }
    if (name_length == 0) goto okrel;

    node = *(uint32_t *)Sound_SetHead;
    while (node != Sound_SetHead) {
        object = FIELD(uint32_t, node, 0xc);
        if (object != self) {
            p = name_text ? name_text : ADDR(String_Empty);
            r = CALL(String_CompareSub, (uint32_t)&((Sound *)object)->name, 0, ((Sound *)object)->name.length, p, name_length);
            if (r == 0) {
                VCALL(FIELD(uint32_t, node, 0xc), SOUND_RELOAD_IF_LOST);
                device = ((DirectSound *)DirectSound_Object)->com;
                r = COM_CALL(device, DSOUND_DUPLICATE_BUFFER, ((Sound *)FIELD(uint32_t, node, 0xc))->buffer, self + 4);
                if (r != 0) goto fail;
                CALL(String_AssignSub, stored, name, 0, String_NoPosition);
                ((Sound *)self)->bytes_per_second = ((Sound *)FIELD(uint32_t, node, 0xc))->bytes_per_second;
                goto okrel;
            }
        }
        CALL(SoundSetIterator_Increment, (uint32_t)&node);
    }

    if (((Sound *)self)->source.obj == NULL) {
        uint32_t source = (uint32_t)&((Sound *)self)->source;
        VCALL(source, 4);
        p = CALL(Mem_Alloc, 4);
        if (p) {
            *(uint32_t *)p = ADDR(AudioReaderFactory_Vtable);
        }
        ((SharedRef *)source)->obj = (void *)p;
        ((SharedRef *)source)->prev = (SharedRef *)source;
        ((SharedRef *)source)->next = (SharedRef *)source;
    }

    p = name_text ? name_text : ADDR(String_Empty);
    FIELD(uint8_t, filename_at, 0) = (uint8_t)name_alloc;
    CALL(String_Tidy, filename_at, 0);
    len = 0;
    while (FIELD(uint8_t, p, len) != 0) len++;
    if ((uint8_t)CALL(String_Reserve, filename_at, len, 1)) {
        uint32_t dst = FIELD(uint32_t, filename_at, 4);
        for (i = 0; i < len; i++) FIELD(uint8_t, dst, i) = FIELD(uint8_t, p, i);
        CALL(String_SetLength, filename_at, len);
    }
    object = (uint32_t)((Sound *)self)->source.obj;
    stream = VCALL(object, READERFACTORY_OPEN, filename_at);
    CALL(String_Tidy, filename_at, 1);
    if (stream == 0) {
        r = CALL(String_ConcatCStrString, filename_at, ADDR(Sound_LoadLogText), name);
        message[0] = 0; message[1] = 0; message[2] = 0; message[3] = 0;
        CALL(String_ConcatCStr, (uint32_t)message, r, ADDR(WavFile_OpenErrorSuffix));
        CALL_THIS(AT_String_ReleaseRef, ADDR(Sound_StringReleaser), message[0], message[1], message[2], message[3]);
        CALL(String_Tidy, filename_at, 1);
        goto fail;
    }

    data_size = VCALL(stream, READER_GET_SIZE);
    desc[0] = sizeof(desc);             /* a DSBUFFERDESC */
    desc[1] = 0xa0;                    /* volume and frequency control */
    desc[2] = data_size;
    desc[3] = 0;
    desc[4] = VCALL(stream, READER_GET_WAVE_FORMAT);

    device = ((DirectSound *)DirectSound_Object)->com;
    r = COM_CALL(device, DSOUND_CREATE_BUFFER, (uint32_t)desc, self + 4, 0);
    if (r != 0) {
        desc[1] = 0x80;                /* volume only */
        device = ((DirectSound *)DirectSound_Object)->com;
        r = COM_CALL(device, DSOUND_CREATE_BUFFER, (uint32_t)desc, self + 4, 0);
        if (r != 0) {
            if (name_text) ReleaseText(name_text);
            return 7;
        }
    }

    buffer = ((Sound *)self)->buffer;
    r = COM_CALL(buffer, DSBUFFER_LOCK, 0, data_size, (uint32_t)&samples, (uint32_t)&data_size, 0, 0, 0);
    if (r == DSERR_BUFFERLOST) {
        buffer = ((Sound *)self)->buffer;
        COM_CALL(buffer, DSBUFFER_RESTORE);
        buffer = ((Sound *)self)->buffer;
        r = COM_CALL(buffer, DSBUFFER_LOCK, 0, data_size, (uint32_t)&samples, (uint32_t)&data_size, 0, 0, 0);
    }
    if (r != 0) {
        if (name_text) ReleaseText(name_text);
        return 8;
    }

    VCALL(stream, READER_SET_LOOPING, 0);
    VCALL(stream, READER_READ, samples, desc[2]);
    VCALL(stream, READER_RELEASE);

    buffer = ((Sound *)self)->buffer;
    r = COM_CALL(buffer, DSBUFFER_UNLOCK, samples, data_size, 0, 0);
    if (r != 0) {
        if (name_text) ReleaseText(name_text);
        return 10;
    }

    buffer = ((Sound *)self)->buffer;
    r = COM_CALL(buffer, DSBUFFER_GET_FORMAT, (uint32_t)format, 0x12, 0);
    if (r == 0 && format[2] != 0) {
        ((Sound *)self)->bytes_per_second = format[2];
    } else {
        ((Sound *)self)->bytes_per_second = 0;
    }

    n = name_length;
    npos = String_NoPosition;
    if (npos < n) n = npos;
    if (stored == name) {
        CALL(String_Erase, stored, n, npos);
        CALL(String_Erase, stored, 0, 0);
    } else {
        if (n != 0 && n == name_length) {
            p = name_text ? name_text : ADDR(String_Empty);
            if (FIELD(uint8_t, p, -1) < 0xfe) {
                CALL(String_Tidy, stored, 1);
                p = name_text ? name_text : ADDR(String_Empty);
                *(uint32_t *)&((String *)stored)->text = p;
                ((String *)stored)->length = name_length;
                ((String *)stored)->room = name_room;
                FIELD(uint8_t, p, -1) = (uint8_t)(FIELD(uint8_t, p, -1) + 1);
                goto tail;
            }
        }
        if ((uint8_t)CALL(String_Reserve, stored, n, 1)) {
            uint32_t dst;
            p = name_text ? name_text : ADDR(String_Empty);
            dst = *(uint32_t *)&((String *)stored)->text;
            for (i = 0; i < n; i++) FIELD(uint8_t, dst, i) = FIELD(uint8_t, p, i);
            ((String *)stored)->length = n;
            FIELD(uint8_t, *(uint32_t *)&((String *)stored)->text, n) = 0;
        }
    }
tail:
    duration = MulDiv1000(data_size, ((Sound *)self)->bytes_per_second);
    ((Sound *)self)->duration_ms = duration;
    if (name_text) ReleaseText(name_text);
    return 0;

okrel:
    CALL(String_Tidy, name, 1);
    return 0;
fail:
    CALL(String_Tidy, name, 1);
    return 1;
}

/* string-like object: releases its sub-object, then erases the first min(len, global) chars of the buffer */
GAME_FN(0x55e8b0, THISCALL, uint32_t, Sound_Unload, (Sound *self)) {
    if (self->buffer == 0) return 0;
    uint32_t *vtbl = (uint32_t *)self->vtbl;
    if ((uint8_t)CALL_THIS(vtbl[SOUND_IS_PLAYING / 4], self) != 0) {
        vtbl = (uint32_t *)self->vtbl;
        CALL_THIS(vtbl[SOUND_FADE_OUT / 4], self);
    }
    if (self->buffer != 0) {
        uint32_t *soundBuffer = (uint32_t *)self->buffer;
        CALL_STD(((uint32_t *)soundBuffer[0])[2], soundBuffer);
        self->buffer = 0;
    }

    /* detach the name's text and assign it back, so the string owns a private copy */
    char *text = (char *)self->name.text;
    uint8_t users;
    uint32_t count = String_NoPosition;
    if (text != 0 && (users = ((uint8_t *)text)[-1]) != 0 && users != 0xff) {
        const char *p = text;
        uint32_t len = 0;
        ((uint8_t *)text)[-1] = (uint8_t)(users - 1);
        self->name.text = 0;
        self->name.length = 0;
        self->name.room = 0;
        while (p[len] != 0) len++;
        CALL(String_AssignN, &self->name, text, len);
    }
    uint32_t length = self->name.length;
    if (length < count) count = length;
    if (count == 0) return 0;
    CALL(Mem_MoveBytes, self->name.text, self->name.text + count, length - count);
    uint32_t rest = self->name.length - count;
    if (rest > 0xfffffffd) CALL(String_ThrowLengthError);
    text = (char *)self->name.text;
    if (text != 0 && (users = ((uint8_t *)text)[-1]) != 0 && users != 0xff) {
        if (rest == 0) {
            ((uint8_t *)text)[-1] = (uint8_t)(users - 1);
            CALL(String_Tidy, &self->name, 0);
            return 0;
        }
        CALL(String_Grow, &self->name, rest);
    } else {
        if (rest == 0) {
            if (text == 0) return 0;
            self->name.length = 0;
            *(uint8_t *)text = 0;
            return 0;
        }
        if (self->name.room < rest) CALL(String_Grow, &self->name, rest);
    }
    self->name.length = rest;
    ((uint8_t *)self->name.text)[rest] = 0;
    return 0;
}

/* If the sound buffer is gone or lost, releases it and loads the sound again from its name */
GAME_FN(0x55e9b0, THISCALL, uint32_t, Sound_ReloadIfLost, (Sound *self)) {
    if (self->name.length != 0) {
        uint32_t buffer = self->buffer;
        if (buffer == 0) return 1;
        uint32_t status = 0;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x24), buffer, (uint32_t)&status);
        if ((status & 2) == 0) return 0;
    }

    if (self->buffer != 0) {
        uint32_t buffer = self->buffer;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 8), buffer);
        self->buffer = 0;
    }

    /* two strings as four words each, the second one is passed to Load by value */
    uint32_t name[4];
    uint32_t argument[4];
    uint8_t allocator = ORIG_STACK(uint8_t, 0xb);
    name[1] = 0;
    name[0] = allocator;
    name[2] = 0;
    name[3] = 0;
    CALL(String_AssignSub, name, (uint32_t)self + 8, 0, String_NoPosition);

    argument[0] = *(uint8_t *)name;
    argument[1] = 0;
    argument[2] = 0;
    argument[3] = 0;
    CALL(String_AssignSub, argument, name, 0, String_NoPosition);

    uint32_t result = VCALL(self, SOUND_LOAD, argument[0], argument[1], argument[2], argument[3]);
    if (name[1]) {
        uint8_t *users = (uint8_t *)name[1] - 1;
        if (*users != 0 && *users != 0xff)
            --*users;
        else
            CALL(Mem_Free, users);
    }
    return result;
}

/* resets a flag, drives a COM media interface through stop/status/restart/start, and invokes the owner's handler on a specific error */
typedef struct PlayedSound PlayedSound;

struct PlayedSound {
    uint32_t *vtbl;       /* 0x00 */
    uint32_t  obj;        /* 0x04  COM interface pointer */
    uint8_t   pad[0x10];  /* 0x08 */
    uint32_t  field_18;   /* 0x18 */
    uint8_t   field_1c;   /* 0x1c */
};
_Static_assert(offsetof(PlayedSound, vtbl) == 0x00, "vtbl");
_Static_assert(offsetof(PlayedSound, obj) == 0x04, "obj");
_Static_assert(offsetof(PlayedSound, field_18) == 0x18, "field_18");
_Static_assert(offsetof(PlayedSound, field_1c) == 0x1c, "field_1c");

static uint32_t ComVtblFn(uint32_t obj, uint32_t off) {
    uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0x00);
    return FIELD(uint32_t, (void *)vtbl, off);
}

GAME_FN(0x55ead0, THISCALL, uint32_t, Sound_PlayFromStart, (PlayedSound *self)) {
    uint32_t obj = self->obj;
    self->field_18 = 0;
    if (obj == 0) {
        return 1;
    }

    CALL_STD(ComVtblFn(obj, 0x34), obj, 0);
    obj = self->obj;
    uint32_t out = (uint32_t)self;
    CALL_STD(ComVtblFn(obj, 0x24), obj, &out);
    if (out & 1) {
        obj = self->obj;
        CALL_STD(ComVtblFn(obj, 0x48), obj);
        obj = self->obj;
        CALL_STD(ComVtblFn(obj, 0x34), obj, 0);
    }

    obj = self->obj;
    uint32_t res;
    if (self->field_1c != 0) {
        res = CALL_STD(ComVtblFn(obj, 0x30), obj, 0, 0, 1);
    } else {
        res = CALL_STD(ComVtblFn(obj, 0x30), obj, 0, 0, 0);
    }
    if (res == 0x88780096u) {
        return CALL_THIS(self->vtbl[0x4c / 4], self);
    }
    return 0;
}

/* fades the volume toward -10000 while a timer runs, then stops and rewinds the buffer and restores the volume */
GAME_FN(0x55eb70, THISCALL, uint32_t, Sound_FadeOutAndRewind, (Sound *self))
{
    if ((VCALL(self, SOUND_IS_PLAYING) & 0xffu) == 0)
        return 0;

    int32_t volume = (int32_t)VCALL(self, SOUND_GET_VOLUME);
    int32_t step = (int32_t)((uint32_t)volume + 10000u) / 25;

    uint8_t *timer = (uint8_t *)guest_frame() + 4;
    CALL(Timer_Construct, timer);
    CALL(Timer_Reset, timer);

    int32_t elapsed = 0;
    do {
        VCALL(self, SOUND_SET_VOLUME, (uint32_t)volume - (uint32_t)elapsed * (uint32_t)step);
        elapsed = (int32_t)CALL(Timer_GetElapsed, timer);
    } while (elapsed < 25);

    VCALL(self, SOUND_SET_VOLUME, 0xffffd8f0u);  /* -10000 */

    uint32_t buffer = self->buffer;
    uint32_t vtbl = *(uint32_t *)buffer;
    CALL_THIS(FIELD(uint32_t, vtbl, 0x48), vtbl, buffer);  /* Stop */

    VCALL(self, SOUND_SET_VOLUME, (uint32_t)volume);

    buffer = self->buffer;
    CALL_STD(FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x34), buffer, 0);  /* SetCurrentPosition(0) */

    CALL(Timer_Destroy, timer);
    return 0;
}

/* lowest bit of the buffer's DirectSound status */
GAME_FN(0x55ec50, THISCALL, uint8_t, Sound_IsPlaying, (Sound *self))
{
    uint32_t status = (uint32_t)self;
    if (!self->buffer)
        return 0;
    CALL_STD(FIELD(uint32_t, FIELD(uint32_t, self->buffer, 0), 0x24), self->buffer, &status);  /* GetStatus */
    return status & 1;
}

/* Stops a playing sound so the next tick starts it again. */
GAME_FN(0x55ec70, THISCALL, uint32_t, Sound_Restart, (Sound *self)) {
    int32_t delay = self->delay;
    self->delay = delay + (delay > 0 ? 1 : delay < 0 ? -1 : 0);

    if ((VCALL(self, SOUND_IS_PLAYING) & 0xff) == 0)
        return 0;

    self->delay = 1;

    uint32_t buffer = self->buffer;
    uint32_t vtbl = *(uint32_t *)buffer;
    return CALL_THIS(FIELD(uint32_t, vtbl, 0x48), vtbl, buffer);
}

/* Counts the delay down and starts the sound once it reaches zero */
GAME_FN(0x55ecb0, THISCALL, uint32_t, Sound_TickDelay, (Sound *self)) {
    uint32_t count = self->delay;
    if (count == 0) return 0;
    count -= 1;
    self->delay = count;
    if (count != 0) return 0;
    uint8_t looping = self->looping;
    uint32_t buffer = self->buffer;
    uint32_t fn = *(uint32_t *)(*(uint32_t *)buffer + 0x30);  /* IDirectSoundBuffer::Play */
    if (looping != 0)
        return CALL_STD(fn, buffer, 0, 0, 1);
    return CALL_STD(fn, buffer, 0, 0, 0);
}

/* sets the volume of the sound's DirectSound buffer */
GAME_FN(0x55ecf0, THISCALL, uint32_t, Sound_SetVolume, (Sound *self, uint32_t volume)) {
    void *buffer = (void *)self->buffer;
    if (!buffer) return 1;
    void *vtbl = *(void **)buffer;
    return CALL_STD(FIELD(uint32_t, vtbl, 0x3c), buffer, volume);
}

/* reads the volume of the sound's buffer into the caller's slot, 0 if the buffer is missing or the call fails */
GAME_FN(0x55ed10, THISCALL, uint32_t, Sound_GetVolume, (Sound *self)) {
    uint32_t *out = (uint32_t *)guest_frame();
    *out = (uint32_t)self;
    uint32_t buffer = self->buffer;
    if (buffer == 0) return 1;
    uint32_t vtable = *(uint32_t *)buffer;
    uint32_t r = CALL_THIS(*(uint32_t *)(vtable + 0x18), vtable, buffer, (uint32_t)out);
    return r == 0 ? *out : 0;
}

/* play position of the sound's buffer in milliseconds, or -1 */
GAME_FN(0x55ed40, THISCALL, uint32_t, Sound_GetProgress, (Sound *self)) {
    void *buffer = (void *)self->buffer;
    if (!buffer) return 0xffffffff;

    uint32_t bytes_per_second = self->bytes_per_second;
    if (!bytes_per_second) return 0xffffffff;

    uint32_t play, write;
    void *vtbl = *(void **)buffer;
    if (CALL_STD(FIELD(uint32_t, vtbl, 0x10), buffer, &play, &write)) return 0xffffffff;

    return (uint32_t)((uint64_t)play * 1000 / bytes_per_second);
}

/* computes (bytes_per_second * progress) / 1000 and forwards it to a stdcall method on the buffer */
GAME_FN(0x55edb0, THISCALL, uint32_t, Sound_SetProgress, (Sound *self, uint32_t progress)) {
    void *buffer = (void *)self->buffer;
    if (!buffer) return 0xffffffff;

    uint32_t bytes_per_second = self->bytes_per_second;
    if (!bytes_per_second) return 0xffffffff;

    uint32_t prod = bytes_per_second * progress;
    uint32_t position = (uint32_t)(((uint64_t)prod * 0x10624dd3ULL) >> 38);
    void *vtbl = *(void **)buffer;
    return CALL_STD(FIELD(uint32_t, vtbl, 0x34), buffer, position);
}

/* reads the frequency of the sound's buffer, -1 without a buffer and -2 if the call fails */
GAME_FN(0x55edf0, THISCALL, uint32_t, Sound_GetFrequency, (Sound *self)) {
    uint32_t *out = (uint32_t *)((uint8_t *)guest_frame() + 0);
    *out = (uint32_t)self;
    void *buffer = (void *)self->buffer;
    if (!buffer) return 0xffffffff;

    void *vtbl = *(void **)buffer;
    if (CALL_STD(FIELD(uint32_t, vtbl, 0x20), buffer, out)) return 0xfffffffe;
    return *out;
}

/* sets the frequency of the sound's buffer, only for 100..100000 Hz or 0 */
GAME_FN(0x55ee20, THISCALL, uint32_t, Sound_SetFrequency, (Sound *self, uint32_t frequency)) {
    void *buffer = (void *)self->buffer;
    if (!buffer) return 1;

    if ((frequency >= 100 && frequency <= 100000) || frequency == 0) {
        void *vtbl = *(void **)buffer;
        if (CALL_STD(FIELD(uint32_t, vtbl, 0x44), buffer, frequency) == 0) return 0;
    }
    return 2;
}

/* play position of the sound's buffer in bytes, or -1 */
GAME_FN(0x55ee60, THISCALL, uint32_t, Sound_GetPlayPosition, (Sound *self)) {
    void *buffer = (void *)self->buffer;
    if (!buffer || !self->bytes_per_second) return 0xffffffff;

    uint32_t play, write;
    void *vtbl = *(void **)buffer;
    if (CALL_STD(FIELD(uint32_t, vtbl, 0x10), buffer, &play, &write)) return 0xffffffff;
    return play;
}

/* Unloads every sound in the set */
GAME_FN(0x55eeb0, CDECLCALL, uint32_t, Sound_StopAll, (void)) {
    if (Sound_SetCount == 0) return 0;
    uint32_t *head = GAME_VAR(uint32_t *, ADDR(Sound_SetHead));
    uint32_t *it = (uint32_t *)*head;
    while (it != GAME_VAR(uint32_t *, ADDR(Sound_SetHead))) {
        uint32_t *sound = (uint32_t *)it[3];
        VCALL(sound, SOUND_UNLOAD);
        CALL(SoundSetIterator_Increment, &it);
    }
    return 0;
}

/* walks the sound set and asks every sound to reload itself if its buffer was lost */
GAME_FN(0x55eef0, CDECLCALL, uint32_t, Sound_ReloadAllLost, (void)) {
    uint32_t *sentinel = (uint32_t *)Sound_SetHead;
    uint32_t *node = FIELD(uint32_t *, sentinel, 0);

    while (node != sentinel) {
        Sound *sound = FIELD(Sound *, node, 0xc);
        VCALL(sound, SOUND_RELOAD_IF_LOST);
        CALL(SoundSetIterator_Increment, &node);
        sentinel = (uint32_t *)Sound_SetHead;
    }
    return 0;
}

/* sets a sound's looping flag */
GAME_FN(0x55ef30, THISCALL, uint32_t, Sound_SetLooping, (Sound *self, uint32_t value)) {
    self->looping = (uint8_t)value;
    return 0;
}

/* splits a non-negative millisecond count into hours, minutes, seconds and milliseconds */
GAME_FN(0x55fdd0, STDCALL, int32_t, Time_SplitMs, (int32_t ms, int32_t *hours, int32_t *minutes, int32_t *seconds, int32_t *millis)) {
    if (ms < 0) {
        return -1;
    }

    int32_t totalSeconds = ms / 1000;
    int32_t totalMinutes = totalSeconds / 60;
    *millis = ms % 1000;
    *seconds = totalSeconds % 60;
    *minutes = totalMinutes % 60;
    *hours = totalMinutes / 60;
    return 0;
}

/* converts non-negative days, hours, minutes and milliseconds to total milliseconds */
GAME_FN(0x55fe60, STDCALL, int32_t, Time_DaysToMs, (uint32_t *out, int32_t days, int32_t hours, int32_t minutes, int32_t millis)) {
    if (days < 0 || hours < 0 || minutes < 0 || millis < 0) {
        return -1;
    }

    uint32_t totalHours = (uint32_t)hours + (uint32_t)days * 24;
    uint32_t totalMinutes = (uint32_t)minutes + totalHours * 60;
    *out = (uint32_t)millis + totalMinutes * 1000;
    return 0;
}

GAME_EMPTY_INIT(0x55feb0, Sound_StaticInit1)
GAME_EMPTY_INIT(0x55fee0, Sound_StaticInit2)
