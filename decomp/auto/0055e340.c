#include "../types/audio_reader.h"
#include "../types/direct_input.h"
#include "../types/sound.h"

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
/* a method of a DirectSound COM object */
#define COM_CALL(object, slot, ...) CALL_STD(FIELD(uint32_t, FIELD(uint32_t, object, 0), slot), object, ##__VA_ARGS__)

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
