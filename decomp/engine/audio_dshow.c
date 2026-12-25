/* Audio read through DirectShow */
#include "../types/audio_reader.h"

/* Adjusts this by the vtordisp at [this-4], then tail-calls AudioReader_SetLooping (which only sets AL). */
GAME_FN(0x491850, THISCALL, uint8_t, AudioReader_SetLoopingThunk, (uint8_t *self, uint32_t value)) {
    return (uint8_t)CALL(AudioReader_SetLooping, self - FIELD(uint32_t, self, -4), value);
}

/* Adjusts this by the vtordisp at [this-4], then tail-calls AudioReader_GetWaveFormat. */
GAME_FN(0x491860, THISCALL, uint32_t, AudioReader_GetWaveFormatThunk, (uint8_t *self)) {
    return CALL(AudioReader_GetWaveFormat, self - *(uint32_t *)(self - 4));
}

/* Returns the ACM stream's output size in bytes, or 0 if acmStreamSize fails. */
GAME_FN(0x491870, THISCALL, uint32_t, AcmReader_GetOutputSize, (uint8_t *self))
{
    uint8_t *base = self - *(uint32_t *)(self - 4);
    uint8_t *source = *(uint8_t **)(base - 0xc);
    uint32_t get_size = *(uint32_t *)(*(uint32_t *)source + 0x20);
    uint32_t source_size = CALL_THIS(get_size, source);
    uint32_t stream = *(uint32_t *)(base - 0x24);
    uint32_t output_size = (uint32_t)(uintptr_t)base;
    uint32_t error = CALL_STD(0x5cff00, stream, source_size, &output_size, 0);

    return error == 0 ? output_size : 0;
}

/* computes the converted output size of an audio block through the ACM stream */
GAME_FN(0x4918b0, THISCALL, uint32_t, AcmReader_SecondsToBytes, (uint8_t *self, uint32_t seconds)) {
    /* the methods get the virtual base at the end of the reader as this, so the fields sit below it */
    AcmReader *reader = (AcmReader *)(self - *(uint32_t *)(self - 4) - offsetof(AcmReader, base_vtbl));
    uint32_t out;

    if (CALL_STD(0x5cff00, reader->acm_stream, reader->format.block_align * reader->format.samples_per_second * seconds, &seconds, 1) != 0)
        return 0;
    if (CALL_STD(0x5cff00, reader->acm_stream, seconds, &out, 0) != 0)
        return 0;
    return out;
}

/* turns milliseconds of output audio into bytes through the output format's rate */
GAME_FN(0x491920, THISCALL, int32_t, AcmReader_MsToBytes, (uint8_t *self, int32_t ms)) {
    /* the methods get the virtual base at the end of the reader as this, so the fields sit below it */
    AcmReader *reader = (AcmReader *)(self - *(uint32_t *)(self - 4) - offsetof(AcmReader, base_vtbl));
    return (int32_t)(ms / 1000 * reader->format.bytes_per_second);
}

/* turns bytes of source audio into milliseconds through the source format's rate */
GAME_FN(0x491950, THISCALL, uint64_t, AcmReader_BytesToMs, (uint8_t *self, uint32_t bytes)) {
    /* the methods get the virtual base at the end of the reader as this, so the fields sit below it */
    AcmReader *reader = (AcmReader *)(self - *(uint32_t *)(self - 4) - offsetof(AcmReader, base_vtbl));
    uint32_t per_second = reader->source_format->bytes_per_second;
    return (uint64_t)bytes * 1000 / per_second;
}

typedef struct ComInitTarget ComInitTarget;

struct ComInitTarget {
    uint8_t pad_00[0x18];
    uint32_t iface; /* 0x18 */
    uint32_t out_1c; /* 0x1c */
};
_Static_assert(offsetof(ComInitTarget, iface) == 0x18 && offsetof(ComInitTarget, out_1c) == 0x1c, "ComInitTarget");

GAME_FN(0x491990, THISCALL, uint32_t, DShowReader_CreateStream, (ComInitTarget *self)) {
    uint32_t hr = WIN32(CoCreateInstance,
                           ADDR(Movie_ClsidAMultiMediaStream), 0, 1, ADDR(Movie_IidIMediaStream), (uint32_t)&self->iface);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    uint32_t iface = self->iface;
    uint32_t vtbl = *(uint32_t *)iface;
    hr = CALL_STD(*(uint32_t *)(vtbl + 0x30), iface, 0, 0, 0);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    iface = self->iface;
    vtbl = *(uint32_t *)iface;
    hr = CALL_STD(*(uint32_t *)(vtbl + 0x3c), iface, 0, ADDR(Guid_IidDDrawStreamSample), 0, 0);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    iface = self->iface;
    vtbl = *(uint32_t *)iface;
    hr = CALL_STD(*(uint32_t *)vtbl, iface, ADDR(Movie_IidIMultiMediaStream), (uint32_t)&self->out_1c);
    return (hr & 0xffffff00u) | ((int32_t)hr >= 0 ? 1u : 0u);
}

/* sets up the reader's DirectShow audio stream, optionally using a server name */
GAME_FN(0x491a00, THISCALL, uint32_t, DShowReader_Open, (uint8_t *self, const char *server))
{
    uint16_t wbuf[260];
    DShowReader *reader = (DShowReader *)(self - 0x3c); /* the object base; this pointer sits 0x3c bytes into it */
    uint32_t hr, ret;
    uint32_t com;

    if (server != NULL) {
        ret = CALL(DShowReader_CreateStream, reader);
        if ((uint8_t)ret == 0)
            return ret;
        WIN32(MultiByteToWideChar, 0, 0, server, 0xffffffffu, wbuf, 0x104);
        com = reader->multimedia_stream;
        hr = CALL_STD((*(uint32_t **)com)[0x40 / 4], com, wbuf, 0xc);
        if ((int32_t)hr < 0)
            return hr & 0xffffff00u;
    }

    com = reader->stream_1c;
    hr = CALL_STD((*(uint32_t **)com)[0x10 / 4], com, 0x5deb00u, &reader->media_stream);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    com = reader->media_stream;
    hr = CALL_STD((*(uint32_t **)com)[0x00 / 4], com, 0x5deab0u, &reader->audio_stream);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    com = reader->audio_stream;
    hr = CALL_STD((*(uint32_t **)com)[0x24 / 4], com, &reader->format);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    hr = WIN32(CoCreateInstance, 0x5deaf0u, 0, 1, 0x5deaa0u, &reader->audio_data);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    com = reader->audio_data;
    hr = CALL_STD((*(uint32_t **)com)[0x1c / 4], com, &reader->format);
    if ((int32_t)hr < 0)
        return hr & 0xffffff00u;

    {
        uint32_t audio = reader->audio_stream;
        uint32_t data = reader->audio_data;
        hr = CALL_STD((*(uint32_t **)audio)[0x2c / 4], audio, data, 0, &reader->com_24);
        if ((int32_t)hr < 0)
            return hr & 0xffffff00u;
    }

    com = reader->multimedia_stream;
    hr = CALL_STD((*(uint32_t **)com)[0x34 / 4], com, &reader->sample);
    return (hr & 0xffffff00u) | ((int32_t)hr >= 0 ? 1u : 0u);
}

/* how far the AudioReader base sits from the start of the reader, as its vbtable says */
static inline uint32_t Base_Offset(volatile DShowReader *reader) {
    return *(volatile uint32_t *)(reader->vbtable + 4);
}

/* A new DirectShow reader. Without a stream of the caller's it sets DirectShow up itself */
GAME_FN(0x491b60, CDECLCALL, uint32_t, DShowReader_Create, (uint32_t stream)) {
    uint32_t object = CALL(Mem_Alloc, sizeof(DShowReader));
    if (object == 0) return 0;
    volatile DShowReader *reader = (volatile DShowReader *)(uintptr_t)object;

    reader->vbtable = ADDR(DShowReader_Vbtable);
    reader->base_vtbl = ADDR(AudioReader_BaseVtable);
    FIELD(volatile uint32_t, object, Base_Offset(reader)) = ADDR(DShowReader_Vtable);
    uint32_t base = Base_Offset(reader);
    FIELD(volatile uint32_t, object, base - 4) = base - 0x3c;

    reader->stream_1c = 0;
    reader->media_stream = 0;
    reader->multimedia_stream = 0;
    reader->com_24 = 0;
    reader->audio_stream = 0;
    reader->audio_data = 0;
    reader->sample = 0;

    uint32_t out = (uint32_t)&reader->multimedia_stream;
    if (stream == 0) {
        if ((uint8_t)CALL(DShowReader_CreateStream, object) != 0) goto done;
        /* the message to throw, in its place on the original's stack */
        uint8_t *slot = (uint8_t *)guest_frame() + 0x10;
        *(volatile uint32_t *)slot = STR(0x5ec8f8, "InitDirectShow Failed");
        out = CALL(Crt_ThrowException, (uint32_t)slot, ADDR(DShow_ThrowInfo));
    }

    uint32_t vtbl = *(volatile uint32_t *)stream;
    CALL_STD(((uint32_t *)vtbl)[0], stream, ADDR(Movie_IidIMediaStream), out);      /* QueryInterface */
    reader->stream_1c = stream;
    vtbl = *(volatile uint32_t *)stream;
    CALL_STD(((uint32_t *)vtbl)[1], stream);                                        /* AddRef */
    CALL(DShowReader_Open, object + 0x3c, 0);

done:
    FIELD(volatile uint8_t, object, offsetof(DShowReader, looping)) = 1;
    return object + Base_Offset(reader);
}

/* gives an object the vtable of the AudioReader virtual base */
GAME_FN(0x491c70, THISCALL, void, AudioReader_ConstructBase, (void *self)) {
    *(uint32_t *)self = ADDR(AudioReader_BaseVtable);
}

GAME_EMPTY_INIT(0x491c80, DShowReader_StaticInit)

/* releases a COM interface pointer through the Release slot of its vtable and clears the field */
static void ReleaseComField(uint32_t *field) {
    uint32_t pointer = *field;
    if (pointer != 0) {
        CALL_STD(*(uint32_t *)(*(uint32_t *)pointer + 8), pointer);
        *field = 0;
    }
}

/* scalar deleting destructor: walks from the AudioReader base subobject back to the DShowReader
 * and releases its COM members */
GAME_FN(0x491cb0, THISCALL, uint32_t, DShowReader_Delete, (uint8_t *self, uint32_t flags)) {
    /* self points at the base subobject; the vtordisp in front of it leads back to the complete object */
    uint32_t adjusted = (uint32_t)(uintptr_t)self - *(uint32_t *)(self - 4);
    uint8_t *obj = (uint8_t *)(uintptr_t)(adjusted - 0x3c);
    DShowReader *reader = (DShowReader *)obj;

    uint32_t vbptr = *(uint32_t *)obj;
    uint32_t vbase_off = *(uint32_t *)(vbptr + 4);
    *(uint32_t *)(obj + vbase_off) = ADDR(DShowReader_Vtable);
    vbptr = *(uint32_t *)obj;
    vbase_off = *(uint32_t *)(vbptr + 4);
    *(uint32_t *)(obj + vbase_off - 4) = vbase_off - 0x3c;

    /* the stream interface is released unconditionally, through vtable slot 0x1c */
    uint32_t stream = reader->stream_1c;
    CALL_STD(*(uint32_t *)(*(uint32_t *)stream + 0x1c), stream, 0);

    ReleaseComField(&reader->multimedia_stream);
    ReleaseComField(&reader->stream_1c);
    ReleaseComField(&reader->media_stream);
    ReleaseComField(&reader->audio_stream);
    ReleaseComField(&reader->audio_data);
    ReleaseComField(&reader->com_24);
    ReleaseComField(&reader->sample);

    reader->base_vtbl = ADDR(AudioReader_BaseVtable);

    if (flags & 1) {
        CALL(Mem_Free, obj);
    }
    return (uint32_t)(uintptr_t)obj;
}

/* the vtable entry for Open: undoes the vtordisp displacement and tail-calls DShowReader_Open, preserving EDX */
GAME_FN(0x491d80, FASTCALL, uint32_t, DShowReader_OpenThunk, (uint32_t self, uint32_t edx, uint32_t arg)) {
    uint32_t disp = *(uint32_t *)(uintptr_t)(self - 4);
    return CALL_FAST(AT_DShowReader_Open, self - disp, edx, arg);
}

/* the address of a COM object's method, slot bytes into its table */
static inline uint32_t Method(uint32_t object, uint32_t slot) {
    return FIELD(uint32_t, FIELD(uint32_t, object, 0), slot);
}

/* reads from the DirectShow streams and, at end of data, restarts from the beginning when looping */
GAME_FN(0x491d90, THISCALL, uint32_t, DShowReader_Read, (uint32_t self, uint32_t buffer, uint32_t size)) {
    /* the reader methods get the virtual base's address as this; the fields sit before it, so step
     * back to the start of the whole object */
    DShowReader *reader = (DShowReader *)(self - FIELD(uint32_t, self, -4) - 0x3c);

    uint32_t audio = reader->audio_data;
    uint32_t table = FIELD(uint32_t, audio, 0);
    /* SetBuffer */
    CALL_THIS(FIELD(uint32_t, table, 0x0c), table, audio, size, buffer, 0);

    uint32_t sample = reader->com_24;
    /* Update */
    uint32_t status = CALL_STD(Method(sample, 0x18), sample, 0, 0, 0, 0);

    if (status == 0x40003) {
        if (reader->looping) {
            uint32_t stream = reader->stream_1c;
            table = FIELD(uint32_t, stream, 0);
            /* Seek to the start */
            CALL_THIS(FIELD(uint32_t, table, 0x28), table, stream, 0, 0);

            uint32_t base = FIELD(uint32_t, reader->vbtable, 4);
            return VCALL((uint8_t *)reader + base, READER_READ, buffer, size);
        }
    } else if ((int32_t)status >= 0) {
        audio = reader->audio_data;
        table = FIELD(uint32_t, audio, 0);
        /* GetInfo writes the number of bytes read over the first argument */
        CALL_THIS(FIELD(uint32_t, table, 0x10), table, audio, 0, 0, &buffer);
        return buffer;
    } else {
        uint32_t stream = reader->stream_1c;
        CALL_STD(Method(stream, 0x1c), stream, 0);
    }

    return 0;
}

/* asks the media position object for the current position and returns it divided by 10000 */
GAME_FN(0x491e40, THISCALL, uint32_t, DShowReader_GetDurationMs, (uint8_t *self)) {
    DShowReader *reader = (DShowReader *)(self - *(uint32_t *)(uintptr_t)(self - 4) - 0x3c);
    uint32_t position = reader->stream_1c;

    if (position == 0)
        return 0;

    uint32_t buf[2];
    uint32_t vtbl = *(uint32_t *)position;
    if ((int32_t)CALL_STD(*(uint32_t *)(uintptr_t)(vtbl + 0x24), position, (uint32_t)(uintptr_t)buf) < 0)
        return 0;

    return CALL(Crt_DivideI64, buf[0], buf[1], 0x2710, 0);
}

/* the vtable entry for GetPositionMs: undoes the vtordisp displacement and tail-calls the real function */
GAME_FN(0x491e90, THISCALL, uint32_t, DShowReader_GetPositionMsThunk, (uint8_t *self)) {
    return CALL(DShowReader_GetPositionMs, self - *(int32_t *)(self - 4));
}

/* asks the multimedia stream for its time and returns it divided by 10000 */
GAME_FN(0x491ea0, THISCALL, uint32_t, DShowReader_GetPositionMs, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t multimedia = FIELD(uint32_t, self, -0x18);
    /* slots of the original frame the stream writes into through the pointers it gets */
    uint32_t *time = (uint32_t *)(frame + 0x04);
    uint32_t *length = (uint32_t *)(frame + 0x0c);
    uint64_t *stamp = (uint64_t *)(frame + 0x14);

    time[0] = 0;
    time[1] = 0;
    length[0] = 0;
    length[1] = 0;
    *stamp = 0;

    if (multimedia == 0) {
        return 0xffffffff;
    }

    uint32_t vtbl = *(uint32_t *)multimedia;
    uint32_t result = CALL_THIS(*(uint32_t *)(vtbl + 0x10), vtbl, multimedia, stamp, time, length);
    if (result != 0) {
        return 0xffffffff;
    }

    return CALL(Crt_DivideI64, time[0], time[1], 10000, 0);
}

/* converts the position from milliseconds using the format's bytes per second, then seeks */
GAME_FN(0x491f10, THISCALL, uint32_t, DShowReader_Seek, (uint8_t *self, uint32_t value)) {
    DShowReader *reader = (DShowReader *)(self - *(uint32_t *)(uintptr_t)(self - 4) - 0x3c);
    uint32_t position = reader->stream_1c;
    uint32_t vtable = *(uint32_t *)position;
    uint64_t product = (uint64_t)value * 0x989680ULL;
    uint64_t quotient = product / reader->format.bytes_per_second;
    uint32_t method = *(uint32_t *)(uintptr_t)(vtable + 0x28);
    uint32_t res = CALL_STD(method, position, (uint32_t)quotient, (uint32_t)(quotient >> 32));
    return (res & 0xFFFFFF00u) | (uint32_t)((int32_t)res >= 0);
}

/* this points at the reader's trailing virtual base; its WaveFormat sits 0x38 bytes before it */
GAME_FN(0x491f60, THISCALL, uint32_t, AudioReader_GetWaveFormat, (uint8_t *self)) {
    return (uint32_t)(self - 0x38);
}

/* adjustor thunk: subtract the offset stored just before this and tail-call the target */
GAME_FN(0x491f70, THISCALL, uint32_t, DShowReader_GetSizeThunk, (uint8_t *self)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    return CALL(DShowReader_GetSize, (uint8_t *)((uint32_t)self - delta));
}

/* The whole length in bytes. This runs on the trailing virtual base, 0x3c into the DShowReader. */
GAME_FN(0x491f80, THISCALL, uint32_t, DShowReader_GetSize, (uint8_t *self)) {
    DShowReader *reader = (DShowReader *)(self - 0x3c);
    uint32_t stream = reader->stream_1c;
    if (stream == 0) {
        return 0;
    }

    uint8_t *slot = (uint8_t *)guest_frame() + 4; /* 8-byte buffer at [esp+8]..[esp+15] after sub esp,8; push ebx */
    uint32_t fn = *(uint32_t *)(*(uint32_t *)stream + 0x24);
    int32_t hr = (int32_t)CALL_STD(fn, stream, slot);
    if (hr < 0) {
        return 0;
    }

    uint32_t block_align = reader->format.block_align;
    uint32_t bytes_per_second = reader->format.samples_per_second * block_align;
    uint64_t duration = ((uint64_t)*(uint32_t *)(slot + 4) << 32) | (uint64_t)*(uint32_t *)slot;
    int64_t bytes = (int64_t)((uint64_t)bytes_per_second * duration);
    bytes = bytes / 1000;
    bytes = bytes / 1000;
    bytes = bytes / 10;

    uint32_t size = (uint32_t)bytes;
    if (block_align != 0) {
        size = (size + block_align - 1) & ~(block_align - 1);
    }
    return size;
}

/* turns a number of seconds into a byte count, using the stream's format */
GAME_FN(0x492010, THISCALL, int32_t, DShowReader_SecondsToBytes, (uint8_t *self, uint32_t seconds)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    DShowReader *reader = (DShowReader *)(self - delta - 0x3c);

    uint32_t bytes = reader->format.block_align;
    bytes *= reader->format.samples_per_second;
    bytes *= seconds;
    return (int32_t)bytes;
}

/* milliseconds for a byte position, given the stream's bytes per second */
GAME_FN(0x492040, THISCALL, uint64_t, DShowReader_BytesToMs, (uint8_t *self, uint32_t bytes)) {
    uint32_t delta = *(uint32_t *)(self - 4);
    DShowReader *reader = (DShowReader *)(self - delta - 0x3c);

    uint32_t product_low = CALL(Crt_Multiply64, bytes, 0, 1000, 0);
    uint64_t product = (((uint64_t)bytes * 1000) & 0xffffffff00000000) | product_low;

    uint32_t bytes_per_second = reader->format.bytes_per_second;
    uint32_t quotient_low = CALL(Crt_DivideU64, (uint32_t)product, (uint32_t)(product >> 32), bytes_per_second, 0);

    uint64_t quotient = product / bytes_per_second;
    return (quotient & 0xffffffff00000000) | quotient_low;
}
